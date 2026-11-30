#!/usr/bin/env python3
"""Portable entry points for the archived process-only samplers and table packers."""
import argparse
import hashlib
import json
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent / "scripts"))
from sampling import sample_sections, validate_process
from finite_sampling import sample_finite, SAMPLE_SEED, VALIDATION_SEED
from pack import package as pack_base
from prepare import package as pack_finite


def process_json(dump, width_map, output):
    rows = dump.read_text(encoding="utf-8").splitlines()
    if not rows or rows[0] != "IRCX_PROCESS_V1":
        raise ValueError("expected the process_dump output format IRCX_PROCESS_V1")
    widths = {}
    for line in width_map.read_text(encoding="utf-8").splitlines():
        if not line.strip() or line.lstrip().startswith("#"):
            continue
        name, width = line.split()
        if name in widths:
            raise ValueError("duplicate nominal width: " + name)
        widths[name] = float(width)
    layers = []
    for row in rows[1:]:
        fields = row.split()
        if fields[0] == "L" and len(fields) == 6:
            layers.append(
                dict(
                    name=fields[1],
                    wmin=float(fields[2]),
                    smin=float(fields[3]),
                    bottom=float(fields[4]),
                    top=float(fields[5]),
                    width=widths[fields[1]],
                    etch=[],
                )
            )
        elif fields[0] == "E":
            nw, ng = map(int, fields[2:4])
            values = list(map(float, fields[4:]))
            if nw < 1 or ng < 1 or len(values) != nw + ng + nw * ng:
                raise ValueError("invalid etch table dimensions")
            layer = next(layer for layer in layers if layer["name"] == fields[1])
            layer["etch"].append(
                dict(
                    width=values[:nw],
                    gap=values[nw : nw + ng],
                    values=[values[nw + ng + i * ng : nw + ng + (i + 1) * ng] for i in range(nw)],
                )
            )
        else:
            raise ValueError("unknown process export row")
    process = dict(window=8.0, layers=layers, etch=True)
    validate_process(process)
    with output.open("x", encoding="utf-8") as stream:
        json.dump(process, stream, indent=2)
        stream.write("\n")


def sample(process_path, output, count, validation_count):
    process = json.loads(process_path.read_text(encoding="utf-8"))
    validate_process(process)
    populations = {}
    for name, sampler, train_seed, test_seed in (
        ("base", sample_sections, 2026102601, 2026102602),
        ("finite", sample_finite, SAMPLE_SEED, VALIDATION_SEED),
    ):
        train = sampler(process, train_seed, count)
        train_set = set(train)
        validation = [
            key for key in sampler(process, test_seed, validation_count) if key not in train_set
        ]
        populations[name] = (train, validation, train_seed, test_seed)
    output.mkdir(parents=True, exist_ok=False)
    metadata = {
        "process_sha256": hashlib.sha256(process_path.read_bytes()).hexdigest(),
        "count_per_family": count,
        "validation_count_per_family": validation_count,
        "target_layout_used": False,
        "reference_values_used": False,
        "populations": {},
    }
    for name, (train, validation, train_seed, test_seed) in populations.items():
        (output / f"{name}.samples").write_text("\n".join(train) + "\n", encoding="utf-8")
        (output / f"{name}.validation.samples").write_text(
            "\n".join(validation) + "\n", encoding="utf-8"
        )
        metadata["populations"][name] = {
            "train": len(train),
            "validation": len(validation),
            "seeds": [train_seed, test_seed],
        }
    (output / "sampling.json").write_text(json.dumps(metadata, indent=2) + "\n", encoding="utf-8")
    print(json.dumps(metadata, indent=2))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    sub = parser.add_subparsers(dest="command", required=True)
    exported = sub.add_parser(
        "process-json", help="combine process_dump text with technology-LEF nominal widths"
    )
    exported.add_argument("--dump", type=Path, required=True)
    exported.add_argument("--width-map", type=Path, required=True)
    exported.add_argument("--output", type=Path, required=True)
    samples = sub.add_parser(
        "sample", help="generate predetermined training and independent validation geometry"
    )
    samples.add_argument("--process", type=Path, required=True)
    samples.add_argument("--output", type=Path, required=True)
    samples.add_argument("--count", type=int, default=128)
    samples.add_argument("--validation-count", type=int, default=8)
    pack = sub.add_parser(
        "pack", help="pack externally characterized outputs in the original V1 format"
    )
    pack.add_argument("--kind", choices=["base", "finite"], required=True)
    pack.add_argument("--process", type=Path, required=True)
    pack.add_argument("--coefficients", type=Path, required=True)
    pack.add_argument("--output", type=Path, required=True)
    pack.add_argument("--count", type=int, default=128)
    args = parser.parse_args()
    if args.command == "process-json":
        process_json(args.dump, args.width_map, args.output)
    elif args.command == "sample":
        sample(args.process, args.output, args.count, args.validation_count)
    elif args.kind == "base":
        pack_base(args.process, args.coefficients, args.output, args.count)
    else:
        pack_finite(
            json.loads(args.process.read_text(encoding="utf-8")),
            args.coefficients,
            args.output,
            args.count,
        )


if __name__ == "__main__":
    main()
