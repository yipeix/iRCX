#!/usr/bin/env bash
set -euo pipefail
artifact_root="$(cd -- "$(dirname -- "$0")" && pwd)"
artifact_build="$(mktemp -d "${TMPDIR:-/tmp}/ircx-paper-check.XXXXXXXX")"
export PYTHONDONTWRITEBYTECODE=1
cd -- "$artifact_root"
python3 -B tools/release.py verify
python3 -B -m unittest discover -s tests -p 'test_*.py' -v
python3 -B -m unittest discover -s library_generation/tests -p 'test_*.py' -v
python3 -B tools/build.py --build-dir "$artifact_build" --jobs "${IRCX_BUILD_JOBS:-4}"
python3 -B tools/check_evidence.py
python3 -B tools/release.py verify
printf 'Checks passed. Build files are outside the release tree: %s\n' "$artifact_build"
