#!/usr/bin/env python3
"""Recompute paper statistics from complete released native report populations.

This analyzes archived reference/baseline/STA measurements. reproduce.sh separately
requires a newly extracted complete SPEF to match the adopted output before this stage.
"""

import argparse
from array import array
import csv
import json
import math
from pathlib import Path

from paper_data import verify_data

ROOT = Path(__file__).resolve().parents[1]
METHODS = ("ircx", "openrcx")


def number(value):
    result = float(value)
    if not math.isfinite(result):
        raise ValueError("nonfinite measurement")
    return result


def statistics(values, quantiles=False, native=False):
    count = len(values)
    if not count:
        raise ValueError("empty measurement population")
    mean = math.fsum(values) / count
    std = math.sqrt(math.fsum((v - mean) ** 2 for v in values) / count)
    result = {
        "count": count,
        "mean": round(mean, 3) if native else mean,
        "std": round(std, 3) if native else std,
        "mae": math.fsum(abs(v) for v in values) / count,
        "min": min(values),
        "max": max(values),
    }
    if quantiles:
        ordered = sorted(abs(v) for v in values)
        for name, fraction in (("median", 0.5), ("p95", 0.95), ("p99", 0.99)):
            position = (count - 1) * fraction
            index = int(position)
            result[name] = ordered[index] + (
                ordered[min(index + 1, count - 1)] - ordered[index]
            ) * (position - index)
    return result


def pairs(path):
    previous = None
    with Path(path).open(newline="") as stream:
        reader = csv.reader(stream)
        if next(reader) != ["victim_id", "aggressor_id", "error_percent"]:
            raise ValueError("invalid native pair header")
        for row in reader:
            if len(row) != 3:
                raise ValueError("invalid native pair record")
            key = int(row[0]), int(row[1])
            if min(key) < 0 or key[0] == key[1] or (previous is not None and key <= previous):
                raise ValueError("native pair IDs must be distinct, unique and sorted")
            previous = key
            yield key, number(row[2])


def method_metrics(folder, method):
    ground = array("d")
    total = array("d")
    seen = set()
    with (folder / (method + ".nets.csv")).open(newline="") as stream:
        for row in csv.DictReader(stream):
            net = int(row["net_id"])
            if net < 0 or net in seen:
                raise ValueError("duplicate or invalid native net ID")
            seen.add(net)
            reference = number(row["reference_ground_ff"])
            if reference <= 0 or number(row["reference_total_ff"]) <= 0:
                raise ValueError("nonpositive reference capacitance denominator")
            ground.append(100 * (number(row["test_ground_ff"]) - reference) / reference)
            total.append(number(row["native_total_error_percent"]))
    result = {"ground": statistics(ground, True), "total": statistics(total, True, True)}
    errors = array("d", (value for _, value in pairs(folder / (method + ".pairs.csv"))))
    result["coupling"] = statistics(errors, native=True)
    return result


def common_metrics(folder):
    left = iter(pairs(folder / "ircx.pairs.csv"))
    right = iter(pairs(folder / "openrcx.pairs.csv"))
    a = next(left, None)
    b = next(right, None)
    values = {method: array("d") for method in METHODS}
    while a is not None and b is not None:
        if a[0] == b[0]:
            values["ircx"].append(abs(a[1]))
            values["openrcx"].append(abs(b[1]))
            a = next(left, None)
            b = next(right, None)
        elif a[0] < b[0]:
            a = next(left, None)
        else:
            b = next(right, None)
    # Also validate tails outside the common population.
    for _ in left:
        pass
    for _ in right:
        pass
    count = len(values["ircx"])
    if not count:
        raise ValueError("no common ordered pairs")
    return {
        "common_ordered_pairs": count,
        "methods": {
            method: {"paper_mae_percent": math.fsum(values[method]) / count} for method in METHODS
        },
    }


def endpoint_metrics(path, cases):
    populations = {}
    with Path(path).open(newline="") as stream:
        for row in csv.DictReader(stream):
            if row["design"] not in cases:
                continue
            key = row["design"], row["method"], row["check"]
            population = populations.setdefault(key, {})
            endpoint = row["endpoint"], row["path_group"]
            if endpoint in population:
                raise ValueError("duplicate timing endpoint/path-group entry")
            reference, test = number(row["reference_ps"]), number(row["test_ps"])
            if not math.isclose(test - reference, number(row["delta_ps"]), abs_tol=1e-8):
                raise ValueError("endpoint difference disagrees with reference/test values")
            population[endpoint] = reference, test
    result = {}
    for key, values in populations.items():
        other = key[0], "openrcx" if key[1] == "ircx" else "ircx", key[2]
        if values.keys() != populations[other].keys():
            raise ValueError("endpoint populations differ between methods")
        errors = [test - ref for ref, test in values.values()]
        mean = math.fsum(ref for ref, _ in values.values()) / len(values)
        sse = math.fsum(error * error for error in errors)
        variance_sum = math.fsum((ref - mean) ** 2 for ref, _ in values.values())
        result[key] = {
            "endpoints": len(errors),
            "mae_ps": math.fsum(abs(v) for v in errors) / len(errors),
            "rmse_ps": math.sqrt(sse / len(errors)),
            "max_abs_ps": max(abs(v) for v in errors),
            "r2": 1 - sse / variance_sum,
        }
    return result


def equal(actual, expected, context, abs_tol=1e-8):
    if not math.isclose(actual, float(expected), rel_tol=1e-10, abs_tol=abs_tol):
        raise ValueError(f"paper statistic differs ({context}): {actual} versus {expected}")


def equal_native_summary(actual, expected, context):
    # A native row is rounded to 0.001 percentage points. Mean and population
    # standard deviation each change by at most 0.0005 pp under that rounding.
    # The separately rounded summary can differ by one further half-unit.
    equal(actual, expected, context, abs_tol=0.0010000001)


def verify_expected(results, endpoints):
    rounding = []

    def compare(actual, expected, context, native_summary=False):
        if native_summary:
            equal_native_summary(actual, expected, context)
            if not math.isclose(actual, float(expected), abs_tol=1e-8):
                rounding.append(
                    {
                        "metric": context,
                        "recomputed": actual,
                        "published": float(expected),
                        "bound_pp": 0.001,
                    }
                )
        else:
            equal(actual, expected, context)

    with (ROOT / "evidence/capacitance_details.csv").open() as stream:
        for row in csv.DictReader(stream):
            if row["design"] not in results:
                continue
            actual = results[row["design"]]["methods"][row["method"]][row["component"]]
            for key in ("count", "mean", "std", "mae", "min", "max"):
                compare(
                    actual[key],
                    row[key],
                    f'{row["design"]}/{row["method"]}/{row["component"]}/{key}',
                    row["component"] == "coupling" and key in ("mean", "std"),
                )
    with (ROOT / "evidence/total_capacitance_accuracy.csv").open() as stream:
        for row in csv.DictReader(stream):
            if row["design"] in results:
                actual = results[row["design"]]["methods"][row["method"]]["total"]
                for key, field in (
                    ("count", "matched_nets"),
                    ("mae", "total_mae_percent"),
                    ("p95", "total_p95_percent"),
                ):
                    equal(actual[key], row[field], f'{row["design"]}/{row["method"]}/{key}')
    large = json.loads((ROOT / "evidence/large_designs.json").read_text())
    common = json.loads((ROOT / "evidence/common_pairs.json").read_text())["cases"]
    for case, result in results.items():
        if case in large:
            for method in METHODS:
                for component in ("ground", "total", "coupling"):
                    for key in ("count", "mean", "std", "mae"):
                        compare(
                            result["methods"][method][component][key],
                            large[case]["methods"][method][component][key],
                            f"{case}/{method}/{component}/{key}",
                            component != "ground" and key in ("mean", "std"),
                        )
            expected = large[case]["common_pairs"]
        else:
            expected = common[case]
        equal(
            result["common_pairs"]["common_ordered_pairs"],
            expected["common_ordered_pairs"],
            case + "/common-pair count",
        )
        for method in METHODS:
            equal(
                result["common_pairs"]["methods"][method]["paper_mae_percent"],
                expected["methods"][method]["paper_mae_percent"],
                case + "/common-pair MAE",
            )
    with (ROOT / "evidence/endpoint_slack_accuracy.csv").open() as stream:
        for row in csv.DictReader(stream):
            key = row["design"], row["method"], row["check"]
            if row["design"] in results:
                for metric in ("endpoints", "mae_ps", "rmse_ps", "max_abs_ps", "r2"):
                    equal(endpoints[key][metric], row[metric], "/".join(key) + "/" + metric)
    return rounding


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--data-dir", type=Path, default=ROOT / "data/paper")
    parser.add_argument("--cases", nargs="+")
    parser.add_argument("--output", required=True, type=Path)
    args = parser.parse_args()
    if args.output.exists():
        parser.error("output already exists")
    verified = verify_data(args.data_dir)
    manifest = json.loads((args.data_dir / "manifest.json").read_text())
    cases = args.cases or list(manifest["cases"])
    if len(set(cases)) != len(cases) or any(case not in manifest["cases"] for case in cases):
        parser.error("unknown or duplicate design")
    results = {}
    for case in cases:
        print(f"Recomputing complete native populations: {case}", flush=True)
        folder = args.data_dir / "reference" / case
        results[case] = {
            "methods": {method: method_metrics(folder, method) for method in METHODS},
            "common_pairs": common_metrics(folder),
        }
    endpoints = endpoint_metrics(args.data_dir / "reference/endpoint_slack.csv", cases)
    rounding = verify_expected(results, endpoints)
    result = {
        "schema": 1,
        "status": "verified",
        "kind": "archived measurements reanalyzed; not a baseline or STA rerun",
        "dataset": verified,
        "cases": results,
        "native_summary_rounding": rounding,
        "endpoint_slack": [
            {"design": k[0], "method": k[1], "check": k[2], **v} for k, v in endpoints.items()
        ],
    }
    with args.output.open("x", encoding="utf-8") as stream:
        json.dump(result, stream, indent=2)
        stream.write("\n")
    print("Native capacitance populations and endpoint statistics match the paper", flush=True)


if __name__ == "__main__":
    main()
