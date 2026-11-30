#!/usr/bin/env python3
"""Export LEF/DEF through an independently installed OpenROAD Python interface."""

import argparse
import json
import os
from pathlib import Path
import shutil
import subprocess


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--openroad", default="openroad")
    parser.add_argument("--job", required=True, type=Path)
    args = parser.parse_args()
    job_path = args.job.resolve(strict=True)
    job = json.loads(job_path.read_text())
    output = Path(job["output"])
    if not output.is_absolute():
        raise ValueError("layout output must be an absolute path")
    if output.exists() or output.is_symlink():
        raise FileExistsError(f"layout output already exists: {output}")
    for path in [job["def"], *job["lefs"]]:
        if not Path(path).is_absolute() or not Path(path).is_file():
            raise ValueError(f"input must be an existing absolute file: {path}")
    if not job["lefs"]:
        raise ValueError("at least one technology LEF is required")
    executable = shutil.which(args.openroad)
    if not executable:
        raise FileNotFoundError(f"OpenROAD executable not found: {args.openroad}")
    env = os.environ.copy()
    env["IRCX_LAYOUT_JOB"] = str(job_path)
    env["PYTHONDONTWRITEBYTECODE"] = "1"
    subprocess.run(
        [
            executable,
            "-no_init",
            "-exit",
            "-python",
            str(Path(__file__).with_name("odb_export.py")),
        ],
        check=True,
        env=env,
    )
    if not output.is_file():
        raise RuntimeError("OpenROAD exited without producing layout data")


if __name__ == "__main__":
    main()
