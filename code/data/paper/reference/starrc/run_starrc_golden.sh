#!/usr/bin/env bash
# SPDX-License-Identifier: BSD-3-Clause
# Copyright (c) 2026 Yipei Xu
# Generate Golden StarRC SPEFs from the bundled DEFs and your local licensed T28 PDK.
set -euo pipefail

script_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
code_root="$(cd -- "${script_dir}/../../../.." && pwd)"

usage() {
  cat <<'EOF'
Usage:
  bash data/paper/reference/starrc/run_starrc_golden.sh \
    --process-root /path/to/licensed/T28 \
    --nxtgrd /path/to/cln28hpc+_1p09m+ut-alrdl_6x2z_typical.nxtgrd \
    --output /path/to/golden-starrc-out \
    [--starrc StarXtract] [--cases "s713 s1238 ..."]
EOF
}

process_roots=()
nxtgrd=""
output=""
starrc_bin="StarXtract"
cases_arg=""

while [[ $# -gt 0 ]]; do
  case "$1" in
    -h|--help) usage; exit 0 ;;
    --process-root) process_roots+=("$2"); shift 2 ;;
    --nxtgrd) nxtgrd="$2"; shift 2 ;;
    --output) output="$2"; shift 2 ;;
    --starrc) starrc_bin="$2"; shift 2 ;;
    --cases) cases_arg="$2"; shift 2 ;;
    *) echo "Unknown argument: $1" >&2; usage >&2; exit 1 ;;
  esac
done

[[ ${#process_roots[@]} -gt 0 && -n "${nxtgrd}" && -n "${output}" ]] || { usage >&2; exit 1; }

python3 -B - "${code_root}" "${script_dir}/cmd.template" "${nxtgrd}" "${output}" "${starrc_bin}" "${cases_arg}" "${process_roots[@]}" <<'PY'
import json, os, shutil, subprocess, sys
from pathlib import Path

code_root = Path(sys.argv[1]).resolve()
template_path = Path(sys.argv[2]).resolve()
nxtgrd = Path(sys.argv[3]).resolve(strict=True)
output = Path(sys.argv[4]).resolve()
starrc_bin = sys.argv[5]
cases_arg = sys.argv[6].split()
roots = [Path(p).resolve(strict=True) for p in sys.argv[7:]]

sys.path.insert(0, str(code_root / "tools"))
from reproduce import resolve_process

manifest = json.loads((code_root / "data/paper/manifest.json").read_text())
catalog = json.loads((code_root / "data/paper/required_process_files.json").read_text())
cases = cases_arg or list(manifest["cases"])
resolved = resolve_process(roots, catalog, cases)
template = template_path.read_text()
output.mkdir(parents=True, exist_ok=True)

for case in cases:
    case_dir = output / case
    case_dir.mkdir(parents=True, exist_ok=True)
    tech = catalog["cases"][case]
    top = manifest["cases"][case]["top"]
    def_file = (code_root / "data/paper" / manifest["cases"][case]["def"]).resolve(strict=True)
    lefs = " ".join(resolved[h] for h in tech["lefs"])
    map_file = resolved[tech["mapping"]]
    spef_out = case_dir / f"{case}.spef"
    cmd_text = (
        template.replace("__BLOCK__", top)
        .replace("__LEF_FILES__", lefs)
        .replace("__DEF_FILE__", str(def_file))
        .replace("__NXTGRD_FILE__", str(nxtgrd))
        .replace("__MAP_FILE__", map_file)
        .replace("__OUTPUT_SPEF__", str(spef_out))
    )
    cmd_path = case_dir / f"cmd.{case}"
    cmd_path.write_text(cmd_text)
    print(f"Wrote {cmd_path}")
    exe = shutil.which(starrc_bin)
    if exe:
        print(f"Running {exe} on {cmd_path}...")
        with (case_dir / "starrc.log").open("w") as log:
            subprocess.run([exe, str(cmd_path)], cwd=case_dir, stdout=log, stderr=subprocess.STDOUT, check=True)
        print(f"Generated Golden SPEF: {spef_out}")
    else:
        print(f"Note: '{starrc_bin}' not on PATH; generated {cmd_path} ready for StarXtract.")
PY
