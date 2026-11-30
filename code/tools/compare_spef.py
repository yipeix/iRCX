#!/usr/bin/env python3
"""Compare iRCX SPEF and OpenRCX SPEF against a Golden reference SPEF.

SPDX-License-Identifier: BSD-3-Clause
Copyright (c) 2026 Yipei Xu
"""

import argparse
from collections import defaultdict
import json
import math
from pathlib import Path
import statistics as stats

ROOT = Path(__file__).resolve().parents[1]


def parse_spef_capacitances(path):
    """Parse per-net total, ground, and ordered inter-net coupling capacitances in fF."""
    names = {}
    nets = set()
    owner = {}
    scale = None
    delimiter = ":"

    def resolve(token):
        if token in names:
            return names[token]
        if delimiter in token:
            base, suffix = token.split(delimiter, 1)
            return names.get(base, base).replace("\\", "") + delimiter + suffix.replace("\\", "")
        return token.replace("\\", "")

    current = None
    mode = None
    in_map = False
    with Path(path).open(encoding="utf-8") as stream:
        for line in stream:
            f = line.split()
            if not f or f[0].startswith("//"):
                continue
            tag = f[0]
            if tag == "*C_UNIT":
                scale = float(f[1]) * {"PF": 1000.0, "FF": 1.0}[f[2].upper()]
            elif tag == "*DELIMITER":
                delimiter = f[1]
            elif tag == "*NAME_MAP":
                in_map = True
                continue
            elif in_map and tag.startswith("*") and tag[1:].isdigit():
                names[tag] = f[1].replace("\\", "")
                continue
            else:
                in_map = False
            if tag == "*D_NET":
                current = resolve(f[1])
                nets.add(current)
                mode = None
            elif tag == "*CONN":
                mode = "conn"
            elif tag in ("*CAP", "*RES", "*END"):
                mode = None
            elif mode == "conn" and tag in ("*I", "*P"):
                key = resolve(f[1])
                owner[key] = current

    cache = {}

    def node_net(token):
        r = cache.get(token)
        if r is not None:
            return r
        node = resolve(token)
        if node in nets:
            r = node
        elif node in owner:
            r = owner[node]
        else:
            prefix = node.rsplit(delimiter, 1)[0]
            if prefix in nets:
                r = prefix
            else:
                raise ValueError("unresolved coupling node: " + node)
        cache[token] = r
        return r

    dnet_total = {}
    ground_parts = defaultdict(list)
    pair_parts = defaultdict(list)
    in_cap = False
    with Path(path).open(encoding="utf-8") as stream:
        for line in stream:
            f = line.split()
            if not f or f[0].startswith("//"):
                continue
            if "//" in f:
                f = f[: f.index("//")]
            if f[0] == "*D_NET":
                current = resolve(f[1])
                dnet_total[current] = float(f[2]) * scale
                in_cap = False
                cache.clear()
            elif f[0].startswith("*"):
                in_cap = f[0] == "*CAP"
            elif in_cap and len(f) == 3:
                ground_parts[current].append(float(f[2]) * scale)
            elif in_cap and len(f) == 4:
                a = node_net(f[1])
                b = node_net(f[2])
                val = float(f[3]) * scale
                other = b if a == current else a
                pair_parts[current, other].append(val)

    ground = {n: math.fsum(ground_parts[n]) for n in nets}
    pairs = {k: math.fsum(v) for k, v in pair_parts.items() if k[0] != k[1]}
    intra = {n: math.fsum(pair_parts.get((n, n), ())) for n in nets}
    inter_sum = defaultdict(list)
    for (a, b), val in pairs.items():
        inter_sum[a].append(val)
    total = {
        n: ground[n] + intra[n] + math.fsum(inter_sum[n])
        for n in nets
    }
    return {"ground": ground, "total": total, "dnet_total": dnet_total, "pairs": pairs}


def summarize_errors(errors):
    count = len(errors)
    if not count:
        return {"count": 0, "mae": 0.0, "std": 0.0, "p95": 0.0}
    mean = math.fsum(errors) / count
    std = math.sqrt(math.fsum((e - mean) ** 2 for e in errors) / count)
    ordered = sorted(abs(e) for e in errors)
    pos = (count - 1) * 0.95
    idx = int(pos)
    p95 = ordered[idx] + (ordered[min(idx + 1, count - 1)] - ordered[idx]) * (pos - idx)
    return {
        "count": count,
        "mean": mean,
        "std": std,
        "mae": math.fsum(abs(e) for e in errors) / count,
        "p95": p95,
    }


def evaluate_candidate(candidate, golden):
    matched_nets = sorted(
        n
        for n in golden["ground"]
        if n in candidate["ground"] and golden["ground"][n] > 0 and golden["total"][n] > 0
    )
    ground_errors = [
        100.0 * (candidate["ground"][n] - golden["ground"][n]) / golden["ground"][n]
        for n in matched_nets
    ]
    total_errors = [
        100.0 * (candidate["total"][n] - golden["total"][n]) / golden["total"][n]
        for n in matched_nets
    ]
    matched_pairs = sorted(
        k
        for k, v in candidate["pairs"].items()
        if v > 0 and k in golden["pairs"] and golden["pairs"][k] > 0 and golden["total"].get(k[0], 0) > 0
    )
    coupling_errors = [
        100.0 * (candidate["pairs"][k] - golden["pairs"][k]) / golden["total"][k[0]]
        for k in matched_pairs
    ]
    return {
        "ground": summarize_errors(ground_errors),
        "total": summarize_errors(total_errors),
        "coupling": summarize_errors(coupling_errors),
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--case", help="design name (e.g. s713) for default OpenRCX path")
    parser.add_argument("--golden", type=Path, required=True, help="Golden reference StarRC SPEF")
    parser.add_argument("--ircx", type=Path, required=True, help="iRCX extracted SPEF")
    parser.add_argument("--openrcx", type=Path, help="OpenRCX baseline SPEF")
    parser.add_argument("--output", type=Path, help="optional JSON output path")
    args = parser.parse_args()

    openrcx_path = args.openrcx
    if openrcx_path is None and args.case:
        candidate = ROOT / "data/paper/baselines/openrcx" / f"{args.case}.spef"
        if candidate.is_file():
            openrcx_path = candidate

    golden = parse_spef_capacitances(args.golden)
    results = {"ircx": evaluate_candidate(parse_spef_capacitances(args.ircx), golden)}
    if openrcx_path is not None:
        results["openrcx"] = evaluate_candidate(parse_spef_capacitances(openrcx_path), golden)

    print(f"{'Method':<10} {'Nets':>8} {'Total MAE (%)':>15} {'Total P95 (%)':>15} {'Ground MAE (%)':>16} {'Coupling MAE (%)':>18}")
    print("-" * 86)
    for method, metrics in results.items():
        print(
            f"{method:<10} {metrics['total']['count']:>8d} "
            f"{metrics['total']['mae']:>15.2f} {metrics['total']['p95']:>15.2f} "
            f"{metrics['ground']['mae']:>16.2f} {metrics['coupling']['mae']:>18.3f}"
        )

    if args.output:
        args.output.write_text(json.dumps(results, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
