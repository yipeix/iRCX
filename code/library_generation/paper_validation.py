#!/usr/bin/env python3
"""Reproduce the current paper's fresh validation selection (seed 2026110302)."""
import argparse
import hashlib
import json
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent / "scripts"))
from finite_sampling import sample_finite


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--process", type=Path, required=True)
    parser.add_argument(
        "--exclude",
        type=Path,
        nargs=3,
        required=True,
        metavar=("TRAIN", "OLD_VALIDATION", "CONTROLS"),
    )
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    excluded = set()
    identities = {}
    for path in args.exclude:
        raw = path.read_bytes()
        identities[path.name] = hashlib.sha256(raw).hexdigest()
        excluded.update(line.split("\t")[0] for line in raw.decode("utf-8").splitlines())
    process = json.loads(args.process.read_text(encoding="utf-8"))
    generated = sample_finite(process, 2026110302, 4)
    keys = [key for key in generated if key not in excluded]
    # The selection logic above is the original fresh_finite.py logic.
    if args.output.exists() or args.output.with_suffix(".json").exists():
        raise FileExistsError("refusing to replace validation outputs")
    with args.output.open("x", encoding="utf-8") as stream:
        stream.write("\n".join(keys) + "\n")
    args.output.with_suffix(".json").write_text(
        json.dumps(
            dict(
                seed=2026110302,
                per_family=4,
                count=len(keys),
                excluded=len(generated) - len(keys),
                target_design_used=False,
                excluded_input_sha256=identities,
                process_sha256=hashlib.sha256(args.process.read_bytes()).hexdigest(),
            ),
            indent=2,
        )
        + "\n",
        encoding="utf-8",
    )


if __name__ == "__main__":
    main()
