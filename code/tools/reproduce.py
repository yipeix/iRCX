#!/usr/bin/env python3
"""Build, extract the bundled paper designs, and verify their complete RC outputs."""

import argparse
from datetime import datetime, timezone
import json
import os
from pathlib import Path
import re
import shutil
import signal
import subprocess
import sys
import time

from paper_data import data_path, sha256, verify_data
from paper_outputs import spef_identity

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "library_generation"))
from source_identity import source_identity


def resolve_process(roots, catalog, cases):
    needed = set()
    for case in cases:
        item = catalog["cases"][case]
        needed.update(item["lefs"])
        needed.update((item["itf"], item["mapping"]))
    names = {catalog["files"][digest]["name"] for digest in needed}
    resolved = {}
    for root in roots:
        root = Path(root).resolve(strict=True)
        if not root.is_dir():
            raise ValueError(f"process root is not a directory: {root}")
        for directory, dirs, files in os.walk(root):
            dirs.sort()
            for name in sorted(names.intersection(files)):
                path = Path(directory) / name
                if not path.is_file():
                    continue
                digest = sha256(path)
                if digest in needed and path.stat().st_size == catalog["files"][digest]["bytes"]:
                    resolved.setdefault(digest, str(path.resolve()))
    missing = needed - resolved.keys()
    if missing:
        details = ", ".join(
            f'{catalog["files"][digest]["name"]} ({digest[:12]})' for digest in sorted(missing)
        )
        raise ValueError("missing original process files or different SHA-256: " + details)
    return resolved


def new_output(path, source_root):
    path = Path(path).resolve()
    if path == source_root or source_root in path.parents:
        raise ValueError("write reproduction output outside the release directory")
    if path.exists() or path.is_symlink():
        raise FileExistsError(f"output already exists: {path}")
    path.mkdir(parents=True, exist_ok=False)
    return path


def write_json(path, value):
    temporary = path.with_suffix(path.suffix + ".tmp")
    temporary.write_text(json.dumps(value, indent=2) + "\n", encoding="utf-8")
    temporary.replace(path)


def run_stage(command, log, cwd, env, timeout):
    start = time.monotonic()
    with Path(log).open("x", encoding="utf-8") as stream:
        process = subprocess.Popen(
            command,
            cwd=cwd,
            env=env,
            stdout=stream,
            stderr=subprocess.STDOUT,
            start_new_session=True,
        )
        try:
            process.wait(timeout=timeout)
        except BaseException:
            try:
                os.killpg(process.pid, signal.SIGKILL)
            except ProcessLookupError:
                pass
            process.wait()
            raise
    if process.returncode:
        raise RuntimeError(f"stage exited with {process.returncode}; see {log}")
    return {"command": command, "seconds": time.monotonic() - start, "log_sha256": sha256(log)}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--process-root",
        type=Path,
        action="append",
        required=True,
        help="directory containing your licensed original LEF/ITF/map files; repeat if needed",
    )
    parser.add_argument("--openroad", default="openroad")
    parser.add_argument("--output", type=Path, required=True)
    parser.add_argument("--build-dir", type=Path, default=ROOT.parent / "ircx-build")
    parser.add_argument("--data-dir", type=Path, default=ROOT / "data/paper")
    parser.add_argument("--cases", nargs="+", help="default: all 13 designs")
    parser.add_argument("--threads", type=int, default=16)
    parser.add_argument("--jobs", type=int, default=min(4, os.cpu_count() or 1))
    parser.add_argument(
        "--timeout",
        type=float,
        default=14400,
        help="maximum seconds for each build, import or extraction stage",
    )
    args = parser.parse_args()
    if args.threads < 1 or args.jobs < 1 or args.timeout <= 0:
        parser.error("threads, jobs and timeout must be positive")
    output = args.output.resolve()
    if output.exists() or output.is_symlink():
        parser.error(f"output already exists: {output}")
    if output == ROOT or ROOT in output.parents:
        parser.error("--output must be outside the release directory")
    build = args.build_dir.resolve()
    if (
        build == ROOT
        or ROOT in build.parents
        or build == output
        or output in build.parents
        or build in output.parents
    ):
        parser.error("build and output must be separate directories outside the release tree")
    data = args.data_dir.resolve()
    print("Checking the bundled paper data...", flush=True)
    verification = verify_data(data)
    manifest = json.loads((data / "manifest.json").read_text())
    expected = json.loads((data / "expected_outputs.json").read_text())
    catalog = json.loads((data / "required_process_files.json").read_text())
    cases = args.cases or list(manifest["cases"])
    if len(set(cases)) != len(cases) or any(
        c not in manifest["cases"] or not re.fullmatch(r"[\w-]+", c) for c in cases
    ):
        parser.error("--cases must contain distinct published design names")
    for case in cases:
        if case not in expected["cases"]:
            raise ValueError(f"missing adopted output identity: {case}")
    process = resolve_process(args.process_root, catalog, cases)
    executable = shutil.which(args.openroad)
    if not executable:
        parser.error(f"OpenROAD not found: {args.openroad}")
    output = new_output(output, ROOT)
    record = {
        "schema": 1,
        "status": "running",
        "started": datetime.now(timezone.utc).isoformat(),
        "scope": "Re-extraction from original captab/DEF; archived baseline/STA evidence analysis",
        "dataset": verification,
        "source": source_identity(ROOT),
        "threads": args.threads,
        "external_process_files": process,
        "openroad": {"path": executable, "sha256": sha256(executable)},
        "cases": {},
        "field_solver_rerun": False,
        "raphael_run": False,
        "sta_rerun": False,
    }
    write_json(output / "run.json", record)
    try:
        print("Building and testing the independent extractor...", flush=True)
        record["build"] = run_stage(
            [
                sys.executable,
                "-B",
                str(ROOT / "tools/build.py"),
                "--build-dir",
                str(build),
                "--jobs",
                str(args.jobs),
            ],
            output / "build.log",
            output,
            None,
            args.timeout,
        )
        record["extractor_sha256"] = sha256(build / "ircx_extract")
        record["layout_reader_check"] = run_stage(
            [sys.executable, "-B", str(ROOT / "tests/read_layout_check.py"), executable],
            output / "layout-reader-test.log",
            output,
            None,
            args.timeout,
        )
        env = {k: v for k, v in os.environ.items() if not k.startswith(("IRCX_", "OMP_"))}
        env.update(
            json.loads((ROOT / "provenance/adopted_configuration.json").read_text())["environment"]
        )
        env["OMP_NUM_THREADS"] = str(args.threads)
        for key in (
            "IRCX_PATTERN_TABLE",
            "IRCX_PATTERN_GRID",
            "IRCX_FINITE_TABLE",
            "IRCX_XLAYER_TABLE",
        ):
            if key in manifest["libraries"]:
                env[key] = str(data_path(data, manifest["libraries"][key]))
        for case in cases:
            print(f"Extracting and checking {case}...", flush=True)
            folder = output / "cases" / case
            folder.mkdir(parents=True)
            tech = catalog["cases"][case]
            job = {
                "lefs": [process[h] for h in tech["lefs"]],
                "def": str(data_path(data, manifest["cases"][case]["def"])),
                "output": str(folder / "layout.jsonl"),
            }
            write_json(folder / "layout-job.json", job)
            config = {
                "thread_num": args.threads,
                "output": str(folder / "spef"),
                "report_geometry": case.startswith("s"),
                "mapping_file": process[tech["mapping"]],
                "corners": [
                    {
                        "name": "typical",
                        "temperature": [25],
                        "itf_file": process[tech["itf"]],
                        "captab_file": str(data_path(data, manifest["libraries"]["legacy_captab"])),
                    }
                ],
            }
            write_json(folder / "config.json", config)
            result = {"status": "running"}
            record["cases"][case] = result
            write_json(output / "run.json", record)
            result["import"] = run_stage(
                [
                    sys.executable,
                    "-B",
                    str(ROOT / "tools/read_layout.py"),
                    "--openroad",
                    executable,
                    "--job",
                    str(folder / "layout-job.json"),
                ],
                folder / "import.log",
                folder,
                None,
                args.timeout,
            )
            result["layout_sha256"] = sha256(folder / "layout.jsonl")
            result["extraction"] = run_stage(
                [
                    str(build / "ircx_extract"),
                    "--config",
                    str(folder / "config.json"),
                    "--layout",
                    str(folder / "layout.jsonl"),
                ],
                folder / "extraction.log",
                folder,
                env,
                args.timeout,
            )
            spef = folder / "spef" / (manifest["cases"][case]["top"] + "_typical_25C.spef")
            result["spef"] = str(spef.relative_to(output))
            result["spef_sha256"] = sha256(spef)
            result["spef_identity"] = spef_identity(spef)
            if result["spef_identity"] != expected["cases"][case]["spef_identity"]:
                raise ValueError(
                    f"{case}: complete SPEF differs from the adopted paper output; see run.json"
                )
            result["status"] = "verified"
            write_json(output / "run.json", record)
        record["native_paper_statistics"] = run_stage(
            [
                sys.executable,
                "-B",
                str(ROOT / "tools/analyze_paper.py"),
                "--data-dir",
                str(data),
                "--cases",
                *cases,
                "--output",
                str(output / "native-statistics.json"),
            ],
            output / "native-statistics.log",
            output,
            None,
            args.timeout,
        )
        record["paper_table_arithmetic"] = run_stage(
            [sys.executable, "-B", str(ROOT / "tools/check_evidence.py")],
            output / "paper-tables.log",
            output,
            None,
            args.timeout,
        )
        changed = [path for digest, path in process.items() if sha256(path) != digest]
        if changed:
            raise ValueError(f"external process files changed during extraction: {changed}")
        if (
            source_identity(ROOT) != record["source"]
            or sha256(data / "manifest.json") != verification["manifest_sha256"]
        ):
            raise ValueError("release source or data manifest changed during reproduction")
        record["dataset_after"] = verify_data(data)
        record["status"] = "verified"
    except BaseException as error:
        record["status"] = "failed"
        record["error"] = f"{type(error).__name__}: {error}"
        raise
    finally:
        record["finished"] = datetime.now(timezone.utc).isoformat()
        write_json(output / "run.json", record)
    print(
        f"Verified complete SPEFs for {len(cases)} designs; results: {output / 'run.json'}",
        flush=True,
    )


if __name__ == "__main__":
    main()
