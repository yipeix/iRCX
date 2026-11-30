#!/usr/bin/env bash
# SPDX-License-Identifier: BSD-3-Clause
# Copyright (c) 2026 Yipei Xu
# Compare iRCX SPEF and bundled OpenRCX SPEF against a Golden StarRC SPEF.
set -euo pipefail

script_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
code_root="$(cd -- "${script_dir}/../../../.." && pwd)"

python3 -B "${code_root}/tools/compare_spef.py" "$@"
