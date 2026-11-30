#!/usr/bin/env python3
"""Execute one external 2-D solve with a retained input, log and acceptance record.

SPDX-License-Identifier: BSD-3-Clause
Copyright (c) 2026 Yipei Xu
"""
import argparse
import fcntl
import hashlib
import json
import math
import os
from pathlib import Path
import signal
import subprocess
import sys
import time

from solver_backends import (
    parse_fastercap,
    parse_raphael,
    validate_maxwell,
    validate_section,
    write_fastercap,
    write_raphael,
)


def run_command(command, directory, timeout, log_name="solver.log"):
    started = time.monotonic()
    env = {**os.environ, "OMP_NUM_THREADS": "1", "OMP_THREAD_LIMIT": "1", "OMP_DYNAMIC": "FALSE"}
    with (directory / log_name).open("w", encoding="utf-8") as log:
        with subprocess.Popen(
            command,
            cwd=directory,
            env=env,
            stdout=log,
            stderr=subprocess.STDOUT,
            start_new_session=True,
        ) as process:
            try:
                deadline = started + timeout
                while True:
                    if (directory / log_name).stat().st_size > 16 * 1024 * 1024:
                        raise RuntimeError("solver log exceeded 16 MiB; stopping failed solver")
                    remaining = deadline - time.monotonic()
                    if remaining <= 0:
                        raise subprocess.TimeoutExpired(command, timeout)
                    try:
                        code = process.wait(timeout=min(0.1, remaining))
                        break
                    except subprocess.TimeoutExpired:
                        continue
            except subprocess.TimeoutExpired:
                os.killpg(process.pid, signal.SIGKILL)
                process.wait()
                raise RuntimeError(
                    f"solver timed out after {timeout:g}s; see {directory / log_name}"
                ) from None
            except BaseException:
                if process.poll() is None:
                    os.killpg(process.pid, signal.SIGKILL)
                    process.wait()
                raise
    if code:
        raise RuntimeError(f"solver exited {code}; see {directory / log_name}")
    if (directory / log_name).stat().st_size > 16 * 1024 * 1024:
        raise RuntimeError("solver log exceeded 16 MiB; stopping failed solver")
    return time.monotonic() - started


def solve(section, config):
    validate_section(section)
    count = section.get("observed_count", len(section["conductors"]))
    backend = config["backend"]
    if backend not in {"raphael", "fastercap", "private"}:
        raise ValueError("backend must be raphael, fastercap or private")
    executable = Path(config["executable"])
    if (
        not executable.is_absolute()
        or not executable.is_file()
        or not os.access(executable, os.X_OK)
    ):
        raise ValueError("solver executable must be an absolute, executable file")
    options = config.get("options", {})
    accuracy = float(options.get("accuracy", 0.01))
    timeout = float(config.get("timeout_seconds", 120))
    if not 0 < accuracy < 1 or not math.isfinite(timeout) or timeout <= 0:
        raise ValueError("accuracy must be in (0,1), timeout must be finite and positive")
    work = Path(config["work_dir"])
    work.mkdir(parents=True, exist_ok=True)
    # Config includes an executable digest when prepared by run.sh. For direct
    # adapter use, include executable metadata to avoid stale cache on upgrades.
    stamp = executable.stat()
    identity = {
        "section": section,
        "config": config,
        "binary_mtime_ns": stamp.st_mtime_ns,
        "binary_size": stamp.st_size,
        "adapter_schema": 6,
    }
    digest = hashlib.sha256(
        json.dumps(identity, sort_keys=True, allow_nan=False).encode()
    ).hexdigest()
    directory = work / digest
    directory.mkdir(exist_ok=True)
    with (directory / "lock").open("w") as lock:
        fcntl.flock(lock, fcntl.LOCK_EX)
        result_path = directory / "result.json"
        if result_path.exists():
            return validate_maxwell(json.loads(result_path.read_text())["maxwell_row"], count)
        (directory / "request.json").write_text(json.dumps(section, indent=2) + "\n")
        record = {
            "schema": 1,
            "backend": backend,
            "capacitance_unit": "fF/um",
            "accepted": False,
            "configuration": config,
            "wall_seconds": 0.0,
            "case_sha256": digest,
            "matrix_diagnostics": {},
        }
        try:
            if backend == "fastercap":
                deck = write_fastercap(section, directory, options)
                preconditioners = {"auto": "-ap", "jacobi": "-pj", "none": "-pn"}
                preconditioner = options.get("preconditioner", "jacobi")
                if preconditioner not in preconditioners:
                    raise ValueError("FasterCap preconditioner must be auto, jacobi or none")
                command = [
                    str(executable),
                    "-b",
                    f"-a{accuracy:.17g}",
                    preconditioners[preconditioner],
                ]
                if options.get("galerkin", False):
                    command.append("-g")
                command.append(deck.name)
                record["command"] = command
                record["wall_seconds"] = run_command(command, directory, timeout)
                row = parse_fastercap(
                    (directory / "solver.log").read_text(errors="replace"),
                    count,
                    accuracy,
                    record["matrix_diagnostics"],
                )
            elif backend == "raphael":
                # Explicit successive grids give an observable acceptance test.
                # This is a discretization check, not a guaranteed error bound.
                previous = None
                grids = int(options.get("grid_points", 10000))
                refinements = int(options.get("max_refinements", 4))
                if refinements < 1 or refinements > 8:
                    raise ValueError("Raphael max_refinements must be between 1 and 8")
                record["grid_checks"] = []
                for level in range(refinements + 1):
                    case = directory / f"grid_{grids}"
                    case.mkdir(exist_ok=True)
                    # A failed earlier attempt may have written a partial or
                    # valid-looking matrix. Only this invocation may supply it.
                    output = case / "result.out"
                    output.unlink(missing_ok=True)
                    deck = write_raphael(
                        section, case, {**options, "grid_points": grids, "max_regrid": 0}
                    )
                    command = [
                        str(executable),
                        "rc2",
                        "-n",
                        "-x",
                        "-N",
                        "-o",
                        "result.out",
                        deck.name,
                    ]
                    record["wall_seconds"] += run_command(command, case, timeout)
                    if not output.is_file():
                        raise ValueError("Raphael produced no result.out")
                    row = parse_raphael(
                        output.read_text(errors="replace"), count, record["matrix_diagnostics"]
                    )
                    change = (
                        None
                        if previous is None
                        else math.sqrt(sum((a - b) ** 2 for a, b in zip(row, previous)))
                        / math.sqrt(sum(a * a for a in row))
                    )
                    record["grid_checks"].append(
                        {"requested_points": grids, "relative_row_change": change}
                    )
                    if change is not None and change <= accuracy:
                        break
                    previous, grids = row, grids * 2
                else:
                    raise ValueError("Raphael successive-grid check did not meet accuracy")
            else:
                # Provider contract: command REQUEST.json RESPONSE.json.
                response = directory / "provider-response.json"
                if response.exists():
                    response.unlink()
                command = [
                    str(executable),
                    str((directory / "request.json").resolve()),
                    str(response.resolve()),
                ]
                record["wall_seconds"] = run_command(command, directory, timeout)
                result = json.loads(response.read_text())
                if (
                    result.get("schema") != 1
                    or result.get("capacitance_unit") != "fF/um"
                    or result.get("converged") is not True
                ):
                    raise ValueError(
                        "private provider must report schema 1, fF/um and converged=true"
                    )
                row = result["maxwell_row"]
            validate_maxwell(row, count)
            record.update(accepted=True, maxwell_row=row)
            result_path.write_text(json.dumps(record, indent=2, allow_nan=False) + "\n")
            return row
        except BaseException as error:
            record["error"] = str(error)
            (directory / "failure.json").write_text(
                json.dumps(record, indent=2, allow_nan=False) + "\n"
            )
            raise


def main():
    def cancelled(signum, frame):
        raise KeyboardInterrupt("solver adapter cancelled")

    signal.signal(signal.SIGTERM, cancelled)
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--config", required=True, type=Path)
    parser.add_argument("--input", required=True, type=Path)
    parser.add_argument("--output", required=True, type=Path)
    args = parser.parse_args()
    try:
        row = solve(json.loads(args.input.read_text()), json.loads(args.config.read_text()))
        with args.output.open("x") as stream:
            stream.write(" ".join(format(value, ".17g") for value in row) + "\n")
    except (OSError, ValueError, RuntimeError, KeyError, TypeError) as error:
        print(f"field solver: {error}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
