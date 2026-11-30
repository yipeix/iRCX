# iRCX: independent parasitic extraction and paper artifact

Yipei Xu's personal **BSD-3-Clause** project. This release includes standalone
pattern generation, external 2-D solver adapters, table construction, the adopted
full-chip extraction algorithms, **the paper's pattern-capacitance tables (`captab`)
and all 13 routed DEFs**, **13 complete original OpenRCX baseline SPEFs**, **the
StarRC `.cmd` template and comparison scripts for Golden reference evaluation**, and
the paper's complete native comparison populations.

[中文指南](README_zh.md) · [Paper reproduction](data/paper/README.md) ·
[Golden `.cmd` & comparison](data/paper/reference/starrc/README.md) ·
[Library generation](library_generation/README.md) ·
[Directory guide](docs/DIRECTORY_GUIDE.md) · [Required user inputs](docs/USER_INPUTS.md) ·
[Paper correspondence](docs/PAPER_ALIGNMENT.md) · [Contributing](CONTRIBUTING.md)

Get the complete v1.0.0 artifact from the private GitHub Release by following
the [download and assembly instructions](docs/DOWNLOAD.md). Large data files
are in the Release parts; the Git checkout contains source and metadata.

Paper reproduction is pinned to **`paper-v1.0.0`** (the same commit as
**`v1.0.0`**), using the adopted paper extractor and pattern-capacitance tables. See the
[paper version binding](docs/PAPER_VERSION.md).

## Reproduce the paper extraction with one command

Install Linux, Python **3.11+**, CMake **3.20+**, a C++20 compiler (tested with
GCC 13), OpenMP and Boost **1.74+** headers. Install
[OpenROAD with Python/OpenDB support](https://openroad.readthedocs.io/en/latest/user/Build.html)
for LEF/DEF input. Generated Flex/Bison parsers and small MIT-licensed headers
are included; ordinary builds need neither parser generators nor Python packages.

Provide the original licensed process LEF, ITF and layer mapping files in a
local directory. Exact filenames and SHA-256 identities are listed in
[data/paper/required_process_files.json](data/paper/required_process_files.json).
The script searches subdirectories; repeat `--process-root` for multiple roots.

```bash
bash reproduce.sh \
  --process-root /path/to/your/licensed/process \
  --openroad /path/to/openroad \
  --output ../paper-reproduction --jobs 4 --threads 64
```

This command checks all bundled inputs, builds and tests the independent
extractor, imports each DEF, computes a new SPEF, compares its complete RC
content to the adopted paper result, recomputes the released native capacitance
and endpoint statistics, and checks the paper tables. It exits nonzero on a
mismatch. Add `--cases s713` for a first small run; omit it for all 13 designs.
The output directory must be new. Each stage retains its log; `run.json` records
source, input and output hashes and reaches `verified` only after all checks.

The unchanged extraction implementation passed this workflow for all 13 designs at 64 extraction
threads from a relocated directory containing spaces. The complete SPEFs match
the adopted outputs. [Validation records](provenance/reproduction.json) include
the exact historical source identity and run logs; 57 checks and 9 sanitizer tests
passed in that run. The later addition of OpenRCX data changes only packaging
and release tests; its checks and fresh s713 run are recorded
[separately](provenance/openrcx_release.json).
The v0.3.1 StarRC addition changes only data, documentation and release metadata;
its file checks and inherited validation scope are recorded in
[starrc_release.json](provenance/starrc_release.json).

The paper's `captab` files are bundled (`data/paper/captab/`), so **no FDM2D,
FasterCap, Raphael or commercial extractor is needed to generate iRCX SPEFs**.
Licensed T28 process inputs and commercial Golden StarRC SPEFs are not
redistributed. To generate Golden StarRC SPEFs with your local PDK and compare
both iRCX SPEFs and the bundled OpenRCX SPEFs (`data/paper/baselines/openrcx/`)
against Golden StarRC, use the provided StarRC `.cmd` template and comparison tool:

```bash
# 1. Generate cmd.<case> (and run StarXtract if available)
bash data/paper/reference/starrc/run_starrc_golden.sh \
  --process-root /path/to/your/licensed/T28 \
  --nxtgrd /path/to/cln28hpc+_1p09m+ut-alrdl_6x2z_typical.nxtgrd \
  --output ../golden-starrc --cases s713

# 2. Compare iRCX SPEF and OpenRCX SPEF against Golden StarRC SPEF
python3 -B tools/compare_spef.py \
  --case s713 \
  --golden ../golden-starrc/s713/s713.spef \
  --ircx ../paper-reproduction/cases/s713/spef/s713_typical_25C.spef \
  --openrcx data/paper/baselines/openrcx/s713.spef
```

See the [Golden `.cmd` and comparison guide](data/paper/reference/starrc/README.md)
and the [data guide](data/paper/README.md) for details.
BlackParrot's validation peaked at 256.4 GiB RSS; plan for a server with at least
384 GiB RAM and 100 GB free working disk for the full suite.

## Build a new captab

```bash
bash build.sh --jobs 4
bash run.sh \
  --itf library_generation/examples/synthetic.itf \
  --width-map library_generation/examples/nominal_widths.map \
  --solver-config library_generation/examples/fastercap.json \
  --samples-per-family 1 --validation-count 1 --threads 2 \
  --output ../synthetic-run
```

Install FasterCap separately and put it on PATH, or set `executable` in a copy
of the solver configuration. Output tables are
`../synthetic-run/library/{patterns,finite}.captab`. A real process requires its
planar ITF, nominal routing-width map and solver configuration. Use
`--samples-per-family 128` for the paper sampling density and `--with-fallback`
for the nominal-width fallback grid. Recharacterizing with a different solver
does not reproduce the original table identities or measured solver runtime.

| Backend | Interface | Verification |
| --- | --- | --- |
| FasterCap | Native 2-D segments and dielectric interfaces | Actual synthetic solves; 64 base and 32 paired rows, 126 solves with retained logs |
| Raphael | RC2 deck, invocation, matrix parsing and refinement checks | Interface only; no installed Raphael was available for execution |
| Private solver | JSON request/response via a separate process | Protocol tests; numerical implementation is external |

FasterCap provides native 2-D support and is used instead of MIT FastCap's
primarily 3-D interface. See [upstream](https://github.com/ediloren/FasterCap),
[the solver protocol](library_generation/solver_interface/README.md), and
[the recorded synthetic run](library_generation/examples/reference/README.md).
FDM2D implementation source, object files, executables, static libraries and
shared libraries are **excluded**. Only declaration/geometry headers and the
external process interface remain. External solvers retain their own licenses.

## Verify and package

```bash
bash run_checks.sh
bash build.sh --build-dir ../ircx-asan --sanitize --jobs 4
python3 -B tools/paper_data.py
# Recompute paper statistics without a PDK or EDA tools:
python3 -B tools/analyze_paper.py --output ../paper-statistics.json
```

`run_checks.sh` verifies the release manifest, unit/integration tests and paper
aggregate arithmetic. `reproduce.sh` additionally runs the real OpenROAD reader
check and complete design extraction. Build files and run outputs stay outside
the release directory; the default build directory is `../ircx-build`.

For an updated release, regenerate the manifest, run checks, then create a new
archive. The archive filename must not already exist.

```bash
python3 -B tools/release.py manifest
bash run_checks.sh
python3 -B tools/release.py zip --output ../ircx-paper-code.zip
```

The packager streams large files, checks every member against the manifest and
rejects binaries, nested archives, symlinks and caches. It creates a local file;
it does not upload. [NOTICE](NOTICE) preserves third-party notices.
[BSD-3-Clause](LICENSE) is also used by research software such as
[DREAMPlace](https://github.com/limbo018/DREAMPlace/blob/master/LICENSE).
Use [CITATION.cff](CITATION.cff) for citation; the exact manuscript binding is in
[provenance/paper_version.json](provenance/paper_version.json).
