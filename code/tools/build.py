#!/usr/bin/env python3
"""Configure, compile and test the independent C++ tools.

SPDX-License-Identifier: BSD-3-Clause
Copyright (c) 2026 Yipei Xu
"""
import argparse
import json
import os
from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "library_generation"))
from source_identity import source_identity


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--build-dir", type=Path, default=ROOT.parent / "ircx-build")
    parser.add_argument("--jobs", type=int, default=min(4, os.cpu_count() or 1))
    parser.add_argument(
        "--sanitize",
        action="store_true",
        help="enable AddressSanitizer and UndefinedBehaviorSanitizer",
    )
    args = parser.parse_args()
    if args.jobs < 1:
        parser.error("--jobs must be positive")
    build = args.build_dir.resolve()
    if build == ROOT or ROOT in build.parents:
        parser.error("--build-dir must be outside the source release directory")
    command = [
        "cmake",
        "-S",
        str(ROOT),
        "-B",
        str(build),
        "-DCMAKE_BUILD_TYPE=Release",
        "-DCAPTAB_SANITIZE=" + ("ON" if args.sanitize else "OFF"),
    ]
    subprocess.run(command, check=True)
    subprocess.run(["cmake", "--build", str(build), "--parallel", str(args.jobs)], check=True)
    subprocess.run(["ctest", "--test-dir", str(build), "--output-on-failure"], check=True)
    record = {
        "schema": 1,
        "compiled_source_sha256": source_identity(ROOT, True)["sha256"],
        "source": source_identity(ROOT),
        "sanitizers": args.sanitize,
        "configure_command": command,
    }
    (build / "build-info.json").write_text(json.dumps(record, indent=2) + "\n")
    print(f"Build and checks passed. Build directory: {build}")


if __name__ == "__main__":
    main()
