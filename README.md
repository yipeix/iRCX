# iRCX

Independent parasitic extraction and reproducible research artifact for
**iRCX: High-Accuracy Open-Source Parasitic Extraction with a Million-Scale 2-D Pattern Library**.
This is Yipei Xu's personal project, licensed under BSD-3-Clause.
The repository remains **Private**; downloads require an authorized GitHub account.

[中文说明](README_zh.md) · [Complete artifact v1.0.0](https://github.com/yipeix/iRCX/releases/tag/v1.0.0) ·
[Code guide](code/README.md) · [Golden `.cmd` & comparison](code/data/paper/reference/starrc/README.md) ·
[User-supplied inputs](code/docs/USER_INPUTS.md)

Paper reproduction is pinned to **`paper-v1.0.0`** (the same commit as
**`v1.0.0`**), using the adopted paper extractor and pattern-capacitance tables. See the
[paper version binding](code/docs/PAPER_VERSION.md).

## Download the complete paper artifact

The full v1.0.0 artifact includes the standalone C++ source, the paper's pattern-capacitance
tables (`captab`), 15 routed DEFs (10 ISCAS designs + 5 larger open-source designs: Ariane,
NVDLA, NutShell, BlackParrot, BOOM), 15 original OpenRCX baseline SPEFs, the 5 large-design
STA SDC constraints (`data/paper/reference/sdc/`), the StarRC `.cmd` template and SPEF
comparison scripts (`data/paper/reference/starrc/` and `tools/compare_spef.py`), and complete
capacitance/STA observations. Commercial Golden StarRC SPEFs, licensed T28 PDK files, and
FDM2D implementation source/libraries are not distributed.

1. Download the base 13-design archive (`ircx-paper-code.zip.partNNN`) and assemble it:

```bash
gh auth login
gh release download v1.0.0 --repo yipeix/iRCX \
  --pattern 'ircx-paper-code.zip.part*' \
  --pattern ircx-paper-code.parts.sha256 \
  --pattern ircx-paper-code.zip.sha256 \
  --pattern ircx-paper-code.verification.json \
  --dir ircx-v1.0.0-download
cd ircx-v1.0.0-download
sha256sum -c ircx-paper-code.parts.sha256 && \
  cat ircx-paper-code.zip.part[0-9][0-9][0-9] > ircx-paper-code.zip && \
  sha256sum -c ircx-paper-code.zip.sha256 && \
  unzip ircx-paper-code.zip
```

2. Download the NutShell + BOOM large-design expansion archive (`ircx-large-add2-nutshell-boom.zip.partNNN`) and extract it into `ircx-paper-code/`:

```bash
gh release download v1.0.0 --repo yipeix/iRCX \
  --pattern 'ircx-large-add2-nutshell-boom.zip.part*' \
  --pattern ircx-large-add2-nutshell-boom.parts.sha256 \
  --pattern ircx-large-add2-nutshell-boom.zip.sha256 \
  --dir ircx-v1.0.0-download
cd ircx-v1.0.0-download
sha256sum -c ircx-large-add2-nutshell-boom.parts.sha256 && \
  cat ircx-large-add2-nutshell-boom.zip.part[0-9][0-9][0-9] > ircx-large-add2-nutshell-boom.zip && \
  sha256sum -c ircx-large-add2-nutshell-boom.zip.sha256 && \
  unzip -o ircx-large-add2-nutshell-boom.zip
cd ircx-paper-code
python3 -B tools/paper_data.py
```

## Extract iRCX SPEFs from the bundled `captab`s and compare against Golden

After supplying your local licensed T28 process inputs, build environment and OpenROAD:

```bash
# 1. Generate iRCX SPEFs directly from the bundled captabs + DEFs
bash reproduce.sh \
  --process-root /path/to/your/licensed/T28 \
  --openroad /path/to/openroad \
  --output ../paper-reproduction --threads 64 --jobs 4

# 2. Generate StarRC cmd.<case> (and Golden SPEF if StarXtract is installed)
bash data/paper/reference/starrc/run_starrc_golden.sh \
  --process-root /path/to/your/licensed/T28 \
  --nxtgrd /path/to/cln28hpc+_1p09m+ut-alrdl_6x2z_typical.nxtgrd \
  --output ../golden-starrc --cases s713

# 3. Compare iRCX SPEF and OpenRCX SPEF against Golden StarRC SPEF
python3 -B tools/compare_spef.py \
  --case s713 \
  --golden ../golden-starrc/s713/s713.spef \
  --ircx ../paper-reproduction/cases/s713/spef/s713_typical_25C.spef \
  --openrcx data/paper/baselines/openrcx/s713.spef
```

## Data and external inputs

| Item | Location in the complete artifact or required input |
| --- | --- |
| Pattern-capacitance tables (`captab`) and 15 routed DEFs | `data/paper/captab/` and `data/paper/def/` |
| 15 OpenRCX baseline SPEFs | `data/paper/baselines/openrcx/`; [mapping](code/data/paper/baselines/openrcx/README.md) |
| 5 large-design STA SDC constraints & summaries | `data/paper/reference/sdc/`, `large5_capacitance.json`, `large5_sta.json` |
| StarRC `.cmd` template & Golden comparison scripts | `data/paper/reference/starrc/cmd.template`, `run_starrc_golden.sh`, `tools/compare_spef.py` |
| Complete native comparison observations | `data/paper/reference/` |
| Original LEFs, ITF and layer map | Reproducer supplies the licensed T28 files listed in the [input guide](code/docs/USER_INPUTS.md) |
| OpenROAD with Python/OpenDB and build tools | Reproducer installs them for fresh extraction |

FDM2D numerical implementation source, object files, executables, static libraries
and shared libraries are **not distributed**. Only three declaration/basic geometry
headers remain. Foundry process payloads and commercial Golden SPEF files are
excluded; third-party notices remain.

See [CITATION.cff](CITATION.cff), [LICENSE](LICENSE) and [NOTICE](NOTICE).
