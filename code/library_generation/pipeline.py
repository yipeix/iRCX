#!/usr/bin/env python3
"""Build process-only base and paired captab libraries with an external solver.

SPDX-License-Identifier: BSD-3-Clause
Copyright (c) 2026 Yipei Xu
"""
import argparse
import hashlib
import json
import math
import os
from pathlib import Path
import shutil
import signal
import subprocess
import sys
import time

from generate import process_json, sample
from pack import package as pack_base
from prepare import package as pack_finite
from source_identity import source_identity

ROOT = Path(__file__).resolve().parents[1]


def validate_build(build):
    path = build / "build-info.json"
    if not path.is_file():
        raise ValueError("build provenance is missing; compile first with build.sh")
    record = json.loads(path.read_text())
    if record.get("compiled_source_sha256") != source_identity(ROOT, True)["sha256"]:
        raise ValueError("compiled source has changed; rebuild with build.sh")
    return record


def sha(path):
    digest = hashlib.sha256()
    with Path(path).open("rb") as stream:
        for block in iter(lambda: stream.read(1024 * 1024), b""):
            digest.update(block)
    return digest.hexdigest()


def load_backend(path, cases):
    path = Path(path).resolve()
    config = json.loads(path.read_text(encoding="utf-8"))
    if config.get("backend") not in {"raphael", "fastercap", "private"}:
        raise ValueError("backend must be raphael, fastercap or private")
    name = config.get("executable", "")
    if not isinstance(name, str) or not name:
        raise ValueError("solver configuration requires executable")
    if "/" in name:
        binary = Path(name)
        if not binary.is_absolute():
            binary = path.parent / binary
    else:
        found = shutil.which(name)
        if found is None:
            raise ValueError(f"solver {name!r} is not on PATH; configure its executable path")
        binary = Path(found)
    binary = binary.resolve()
    if not binary.is_file() or not os.access(binary, os.X_OK):
        raise ValueError(f"solver is unavailable or not executable: {binary}")
    config.update(
        executable=str(binary), executable_sha256=sha(binary), work_dir=str(cases.resolve())
    )
    return config


def check_base_coefficients(path):
    count = 0
    for line in path.read_text().splitlines():
        key, values = line.split("\t")
        fields = key.split()
        expected = 1 + int(fields[5]) + int(fields[6])
        caps = list(map(float, values.split()))
        if (
            len(caps) != expected
            or not all(math.isfinite(x) and x >= 0 for x in caps)
            or sum(caps) <= 0
        ):
            raise ValueError("invalid or incomplete base coefficients; captab was not published")
        count += 1
    if not count:
        raise ValueError("empty base characterization output")
    return count


def execute(command, logfile, env, allowed_codes=(0,)):
    print("Running", Path(command[0]).name, "->", logfile.name, flush=True)
    with logfile.open("w") as stream:
        with subprocess.Popen(
            [str(x) for x in command],
            stdout=stream,
            stderr=subprocess.STDOUT,
            env=env,
            start_new_session=True,
        ) as process:
            try:
                returncode = process.wait()
            except BaseException:
                os.killpg(process.pid, signal.SIGTERM)
                try:
                    process.wait(timeout=5)
                except subprocess.TimeoutExpired:
                    os.killpg(process.pid, signal.SIGKILL)
                    process.wait()
                raise
    if returncode not in allowed_codes:
        raise RuntimeError(f"{Path(command[0]).name} exited {returncode}; inspect {logfile}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--itf", required=True, type=Path, help="planar process technology in um")
    parser.add_argument(
        "--width-map",
        required=True,
        type=Path,
        help="one routing-layer name and nominal width in um per line",
    )
    parser.add_argument(
        "--solver-config",
        required=True,
        type=Path,
        help="backend, executable and numerical settings in JSON",
    )
    parser.add_argument(
        "--output", required=True, type=Path, help="new run directory outside the source tree"
    )
    parser.add_argument("--build-dir", type=Path, default=ROOT.parent / "ircx-build")
    parser.add_argument("--samples-per-family", type=int, default=128)
    parser.add_argument(
        "--validation-count",
        type=int,
        default=8,
        help="generate an independent geometry set; no implicit validation solves",
    )
    parser.add_argument(
        "--threads",
        type=int,
        default=1,
        help="concurrent solver processes; respect available licenses",
    )
    parser.add_argument(
        "--with-fallback",
        action="store_true",
        help="also characterize the 17-spacing fallback grid used in the paper",
    )
    args = parser.parse_args()
    output, build = args.output.resolve(), args.build_dir.resolve()
    itf, widths = args.itf.resolve(), args.width_map.resolve()
    if output == ROOT or ROOT in output.parents:
        parser.error("--output must be outside the source release directory")
    if min(args.samples_per_family, args.validation_count, args.threads) < 1 or args.threads > 128:
        parser.error("counts must be positive and --threads must be at most 128")
    if output.exists():
        parser.error("--output already exists; choose a new directory to preserve previous runs")
    try:
        build_record = validate_build(build)
        config = load_backend(args.solver_config, output / "cases")
        for path in [
            itf,
            widths,
            build / "library_generation/process_dump",
            build / "library_generation/base_characterize",
            build / "library_generation/paired_characterize",
        ]:
            if not path.is_file():
                raise ValueError(f"required file missing: {path}; compile first with build.sh")
        output.mkdir(parents=True, exist_ok=False)
        (output / "backend.json").write_text(json.dumps(config, indent=2) + "\n")
        env = {
            **os.environ,
            "CAPTAB_SOLVER_CONFIG": str(output / "backend.json"),
            "CAPTAB_SOLVER_ADAPTER": str(ROOT / "library_generation/solve.py"),
            "CAPTAB_PYTHON": sys.executable,
            "OMP_DYNAMIC": "FALSE",
        }
        record = {
            "schema": 1,
            "status": "running",
            "backend": config,
            "process_itf_sha256": sha(itf),
            "width_map_sha256": sha(widths),
            "samples_per_family": args.samples_per_family,
            "threads": args.threads,
            "target_layout_used": False,
            "reference_values_used": False,
            "paper_results_reproduced": False,
            "source": source_identity(ROOT),
            "build": build_record,
            "executables": {
                name: sha(build / "library_generation" / name)
                for name in ["process_dump", "base_characterize", "paired_characterize"]
            },
        }
        started = time.monotonic()
        (output / "run.json").write_text(json.dumps(record, indent=2) + "\n")
        try:
            execute(
                [build / "library_generation/process_dump", itf, output / "process.txt"],
                output / "process.log",
                env,
            )
            process_json(output / "process.txt", widths, output / "process.json")
            sample(
                output / "process.json",
                output / "requests",
                args.samples_per_family,
                args.validation_count,
            )
            for kind, tool in [("base", "base_characterize"), ("finite", "paired_characterize")]:
                execute(
                    [
                        build / "library_generation" / tool,
                        itf,
                        output / "requests" / f"{kind}.samples",
                        output / f"{kind}.table",
                        "1",
                        args.threads,
                    ],
                    output / f"{kind}.log",
                    env,
                    allowed_codes=(0, 2) if kind == "finite" else (0,),
                )
                if kind == "base":
                    check_base_coefficients(output / "base.table")
            check_base_coefficients(output / "base.table")
            staging = output / "pending_library"
            staging.mkdir()
            pack_base(
                output / "process.json",
                output / "base.table",
                staging / "patterns.captab",
                args.samples_per_family,
            )
            pack_finite(
                json.loads((output / "process.json").read_text()),
                output / "finite.table",
                staging / "finite.captab",
                args.samples_per_family,
            )
            if args.with_fallback:
                execute(
                    [
                        build / "library_generation/fallback_characterize",
                        "--itf",
                        itf,
                        "--out",
                        staging / "lef_grid192.captab",
                        "--family",
                        "grid",
                        "--dummy",
                        "-1",
                        "--widths",
                        "1",
                        "--etch",
                        "0",
                        "--scaled",
                        "0",
                        "--physical-scale",
                        "1",
                        "--ratios",
                        "1,1.5,2,2.5,3,3.5,4,4.5,5,6,8,10,12,24,48,96,192",
                        "--threads",
                        args.threads,
                        "--width-map",
                        widths,
                    ],
                    output / "fallback.log",
                    env,
                )
            staging.rename(output / "library")
            record.update(
                status="complete",
                wall_seconds=time.monotonic() - started,
                libraries={p.name: sha(p) for p in (output / "library").glob("*.captab")},
            )
            print("Libraries ready:", output / "library", flush=True)
        except BaseException as error:
            record.update(
                status="failed", error=str(error), wall_seconds=time.monotonic() - started
            )
            raise
        finally:
            (output / "run.json").write_text(json.dumps(record, indent=2) + "\n")
    except (OSError, ValueError, RuntimeError, KeyError) as error:
        print(f"captab: {error}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
