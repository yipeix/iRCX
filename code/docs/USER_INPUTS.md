# What users must supply / 用户需自行提供的内容

The package includes the author's four captabs, 13 DEFs, 13 complete original
OpenRCX SPEFs, 13 complete original StarRC reference SPEFs and complete archived
comparison observations. The project's
license does not supply a foundry process or external tool installation.
[中文概览](../README_zh.md#文件在哪里需要自己准备什么) ·
[Directory guide](DIRECTORY_GUIDE.md) · [Paper workflow](../data/paper/README.md)

## Choose the workflow

| Goal | Already included | Supply yourself |
| --- | --- | --- |
| Inspect the OpenRCX baseline or compare it with your own SPEF | Complete `data/paper/baselines/openrcx/<design>.spef` files and their index | Your comparison tool and, if applicable, your own SPEF; no process files are needed to read the supplied baseline |
| Inspect the StarRC reference or compare it with OpenRCX/iRCX | Complete `data/paper/reference/spef/<design>.spef` files and their index | A SPEF-aware comparison tool; no StarRC installation or process files are needed to read the supplied outputs. Convert fF/pF units |
| Recompute published capacitance/endpoint statistics | All native matched observations, QoR observations and analysis scripts | Python 3.11+; no PDK, field solver, OpenROAD or commercial EDA tools |
| Rebuild and re-extract the paper's iRCX results | Independent extraction source, original captabs, routed DEFs and expected output identities | Original process LEFs, ITF, layer map; Python/OpenDB-enabled OpenROAD; Linux build environment below |
| Generate a new captab with FasterCap or Raphael | Sampling/packing code, solver adapters, synthetic example ITF/width map/configuration | Installed external solver (and Raphael license if chosen); for a real process, planar ITF, nominal routing-width map and solver JSON configuration |
| Independently regenerate OpenRCX baseline results | Archived complete outputs and origin/rules hashes | OpenRCX installation, original process LEFs and process extraction rules (`RCtypical.rules` for the adopted runs); original baseline settings/tool version. This extra rerun is outside `reproduce.sh` |
| Independently rerun StarRC reference extraction or STA | Complete original StarRC outputs and archived comparison/endpoint/QoR observations | Corresponding licensed tools, process models, timing libraries, gate-level netlists, SDC constraints and original analysis settings. These extra reruns are outside the supplied one-command workflow |

The field solver is needed only when making a new captab. The paper extraction
workflow uses the bundled original captabs. A different solver produces a new
characterization and must be validated separately; it is not promised to
reproduce the original captab bytes or private solver runtime. Raphael's
interface is provided, but actual Raphael execution has not been validated.

## Exact process files for paper extraction

The authoritative list is
[`data/paper/required_process_files.json`](../data/paper/required_process_files.json).
Its `files` map is keyed by full SHA-256 and gives each filename, byte count and
role. Its `cases` map gives the ordered LEF list and ITF/map identities for each
design. It contains **85 unique file identities: 83 LEFs, one ITF and one map**.
The ten ISCAS cases each use 79 LEFs; each large design uses 62. The script
resolves only the process inputs for the selected designs, preserving recorded
LEF load order. The file list includes the original loaded cell/macro libraries,
even when a selected design instantiates only part of them.

| Kind | Exact name or family | Purpose |
| --- | --- | --- |
| Technology LEF | `tsmcn28_9lm6X2ZUTRDL.tlef` | Layer, routing and via definitions |
| Cell and macro LEFs | `tcbn28hpcplus*.lef`, `PLLTS28HPMLAINT.lef`, IO and SRAM/macro LEFs; every exact identity is listed below | Cell sizes, pins, obstructions and macro geometry |
| ITF | `cln28hpc+_1p09m+ut-alrdl_6x2z_typical.itf` | Adopted interconnect process stack |
| Layer mapping | `tsmcn28_9lm6X2ZUTRDL.star2def.map` | ITF-to-layout layer correspondence |

Place files you are authorized to use in any local directory or directories.
Preserve their filenames; the script searches recursively and checks content
hashes. A different PDK revision with the same filename does not satisfy exact
paper reproduction. Missing or altered inputs fail preflight with the expected
names/hashes. These process payloads are not included in the release.

From the artifact root, first try one small design:

```bash
bash reproduce.sh \
  --process-root /path/to/technology-and-cell-lefs \
  --process-root /path/to/itf-and-map \
  --openroad /path/to/openroad \
  --cases s713 --threads 4 --jobs 4 \
  --output ../paper-s713
```

Omit `--cases s713` to run all 13 designs. Choose a **new output directory** for
each run. Timing `.db`/`.lib` libraries, gate-level Verilog and SDC files are not
required by this extraction workflow. OpenRCX rules are also unnecessary when
using the supplied baseline SPEFs and archived comparison statistics.

The build environment is Linux, Python 3.11+, CMake 3.20+, a C++20 compiler
(GCC 13 was tested), OpenMP and Boost 1.74+ headers. OpenROAD must support its
Python/OpenDB interface. No Python third-party packages or Flex/Bison generators
are required for ordinary builds. See
[`provenance/environment.json`](../provenance/environment.json) for the tested
environment. For all designs, plan for at least 384 GiB RAM and 100 GB free
working disk; a small-case run needs substantially less.

## Inputs for a new captab

| Argument | Meaning | Included example |
| --- | --- | --- |
| `--itf` | Planar process stack accepted by the included parser | `library_generation/examples/synthetic.itf` |
| `--width-map` | One `LAYER WIDTH_UM` line per routing layer; names must match the ITF | `library_generation/examples/nominal_widths.map` |
| `--solver-config` | Backend, executable path and numerical/domain settings | `library_generation/examples/fastercap.json` or `raphael.json` |
| `--output` | New writable directory outside the source tree | For example, `../new-captab` |

The **nominal-width map** above is different from the **layer-name mapping**
used by full-chip extraction. The example stack is synthetic and does not
replace the original foundry process. Copy a solver configuration and set its
`executable` to your installation; follow the
[library guide](../library_generation/README.md) for units, geometry assumptions
and convergence checks. `bash build.sh` builds the tools, and `bash run.sh ...`
then generates `library/patterns.captab` and `library/finite.captab` in the output
directory. The original private solver source and libraries are not required
or supplied.

## Complete process filename checklist

The table below is a readable projection of `required_process_files.json`.
SHA-256 prefixes distinguish revisions; the JSON contains the complete hashes
and exact per-design ordering. `ISCAS` denotes the ten small cases; `large`
denotes NVDLA, Ariane and BlackParrot.

| Role | Filename | Used by | SHA-256 prefix |
| --- | --- | --- | --- |
| lefs | `tsmcn28_9lm6X2ZUTRDL.tlef` | ISCAS, large | `af9f8767290b` |
| lefs | `PLLTS28HPMLAINT.lef` | ISCAS | `7fc5e1aa62c8` |
| lefs | `tcbn28hpcplusbwp30p140cg.lef` | ISCAS | `ec7dff0de300` |
| lefs | `tcbn28hpcplusbwp30p140hvt.lef` | ISCAS, large | `1ba0378cfcdb` |
| lefs | `tcbn28hpcplusbwp30p140.lef` | ISCAS, large | `a075e1fa8d1c` |
| lefs | `tcbn28hpcplusbwp30p140lvt.lef` | ISCAS, large | `76ada24244c2` |
| lefs | `tcbn28hpcplusbwp30p140mb.lef` | ISCAS, large | `7cd6c39314d6` |
| lefs | `tcbn28hpcplusbwp30p140mblvt.lef` | ISCAS, large | `0b2f47abec79` |
| lefs | `tcbn28hpcplusbwp30p140opphvt.lef` | ISCAS, large | `b92a772609fb` |
| lefs | `tcbn28hpcplusbwp30p140opp.lef` | ISCAS, large | `8092a0f6d25f` |
| lefs | `tcbn28hpcplusbwp30p140opplvt.lef` | ISCAS, large | `7a741c3a60d6` |
| lefs | `tcbn28hpcplusbwp30p140oppuhvt.lef` | ISCAS, large | `28efcb25b495` |
| lefs | `tcbn28hpcplusbwp30p140oppulvt.lef` | ISCAS, large | `387f21a9229a` |
| lefs | `tcbn28hpcplusbwp30p140uhvt.lef` | ISCAS, large | `4f631704e182` |
| lefs | `tcbn28hpcplusbwp30p140ulvt.lef` | ISCAS, large | `f08167dbb06e` |
| lefs | `tcbn28hpcplusbwp35p140cghvt.lef` | ISCAS | `86d7bc819f1f` |
| lefs | `tcbn28hpcplusbwp35p140cg.lef` | ISCAS | `90ac09f09e04` |
| lefs | `tcbn28hpcplusbwp35p140hvt.lef` | ISCAS, large | `e4e003dc2a73` |
| lefs | `tcbn28hpcplusbwp35p140.lef` | ISCAS, large | `c1d0f2ad27ef` |
| lefs | `tcbn28hpcplusbwp35p140lvt.lef` | ISCAS, large | `3a262687aeec` |
| lefs | `tcbn28hpcplusbwp35p140mbhvt.lef` | ISCAS, large | `e428c36b9b0d` |
| lefs | `tcbn28hpcplusbwp35p140mb.lef` | ISCAS, large | `f6ed68149ab8` |
| lefs | `tcbn28hpcplusbwp35p140mblvt.lef` | ISCAS, large | `cad897544438` |
| lefs | `tcbn28hpcplusbwp35p140opphvt.lef` | ISCAS, large | `cd658281a3c3` |
| lefs | `tcbn28hpcplusbwp35p140opp.lef` | ISCAS, large | `11cf7dc83cf9` |
| lefs | `tcbn28hpcplusbwp35p140opplvt.lef` | ISCAS, large | `6c9d5199394b` |
| lefs | `tcbn28hpcplusbwp35p140oppuhvt.lef` | ISCAS, large | `483f5c0ba7b9` |
| lefs | `tcbn28hpcplusbwp35p140oppulvt.lef` | ISCAS, large | `7db465b2915e` |
| lefs | `tcbn28hpcplusbwp35p140uhvt.lef` | ISCAS, large | `085e212503b7` |
| lefs | `tcbn28hpcplusbwp35p140ulvt.lef` | ISCAS, large | `7b10b463eef2` |
| lefs | `tcbn28hpcplusbwp40p140cgcwhvt.lef` | ISCAS | `a9ced10e183b` |
| lefs | `tcbn28hpcplusbwp40p140cgcw.lef` | ISCAS | `ce56c27c7a68` |
| lefs | `tcbn28hpcplusbwp40p140cgehvt.lef` | ISCAS | `469ac11b58db` |
| lefs | `tcbn28hpcplusbwp40p140cghvt.lef` | ISCAS | `0daf787d787d` |
| lefs | `tcbn28hpcplusbwp40p140cg.lef` | ISCAS | `01d408f8a102` |
| lefs | `tcbn28hpcplusbwp40p140cguhvt.lef` | ISCAS | `c1f8b68df809` |
| lefs | `tcbn28hpcplusbwp40p140ehvt.lef` | ISCAS | `068e97e358cf` |
| lefs | `tcbn28hpcplusbwp40p140hvt.lef` | ISCAS, large | `fb40c6569f40` |
| lefs | `tcbn28hpcplusbwp40p140.lef` | ISCAS, large | `44f50b6fcd71` |
| lefs | `tcbn28hpcplusbwp40p140lvt.lef` | ISCAS, large | `6257dceefeaa` |
| lefs | `tcbn28hpcplusbwp40p140mbhvt.lef` | ISCAS, large | `85581754bdb4` |
| lefs | `tcbn28hpcplusbwp40p140mb.lef` | ISCAS, large | `9a1f79cf8742` |
| lefs | `tcbn28hpcplusbwp40p140oppehvt.lef` | ISCAS | `d4c97dcf8e21` |
| lefs | `tcbn28hpcplusbwp40p140opphvt.lef` | ISCAS, large | `79fb79579bfe` |
| lefs | `tcbn28hpcplusbwp40p140opp.lef` | ISCAS, large | `d367ae4b9105` |
| lefs | `tcbn28hpcplusbwp40p140opplvt.lef` | ISCAS, large | `055b5fb6d067` |
| lefs | `tcbn28hpcplusbwp40p140oppuhvt.lef` | ISCAS, large | `b3576bd5d28b` |
| lefs | `tcbn28hpcplusbwp40p140uhvt.lef` | ISCAS, large | `0e8620368b65` |
| lefs | `tpbn28v_9lm.lef` | ISCAS, large | `7c4748b276f2` |
| lefs | `tpbn28v.lef` | ISCAS, large | `8ff1896762bb` |
| lefs | `tphn28hpcpgv18_9lm.lef` | ISCAS, large | `6cb98554f03a` |
| lefs | `ts1n28hpcplvtb2048x48m8sw_180a.lef` | ISCAS | `d9dd1e80ffd8` |
| lefs | `ts1n28hpcplvtb512x128m4sw_180a.lef` | ISCAS | `e41b8becfe5b` |
| lefs | `ts1n28hpcplvtb512x64m4sw_180a.lef` | ISCAS | `f30ecb3f61e2` |
| lefs | `ts1n28hpcplvtb8192x64m8sw_180a.lef` | ISCAS | `14303af03732` |
| lefs | `ts5n28hpcplvta128x32m2f_130a.lef` | ISCAS, large | `62937ffb26b4` |
| lefs | `ts5n28hpcplvta128x64m2f_130a.lef` | ISCAS, large | `76a7427068bb` |
| lefs | `ts5n28hpcplvta128x80m2f_130a.lef` | ISCAS, large | `a7f72e1b7921` |
| lefs | `ts5n28hpcplvta128x8m2f_130a.lef` | ISCAS, large | `1f6171a639b0` |
| lefs | `ts5n28hpcplvta256x16m2f_130a.lef` | ISCAS, large | `43bce1447c79` |
| lefs | `ts5n28hpcplvta256x32m4fw_130a.lef` | ISCAS, large | `a5a244118188` |
| lefs | `ts5n28hpcplvta32x128m2f_130a.lef` | ISCAS, large | `ad2a10ebed19` |
| lefs | `ts5n28hpcplvta32x32m2f_130a.lef` | ISCAS, large | `9bc1742dffb7` |
| lefs | `ts5n28hpcplvta512x64m4f_130a.lef` | ISCAS, large | `a1c79c42f813` |
| lefs | `ts5n28hpcplvta64x100m2fw_130a.lef` | ISCAS | `79f5844ebaea` |
| lefs | `ts5n28hpcplvta64x128m2f_130a.lef` | ISCAS, large | `c0ada24f8c31` |
| lefs | `ts5n28hpcplvta64x128m2fw_130a.lef` | ISCAS, large | `0fb1a967d87c` |
| lefs | `ts5n28hpcplvta64x32m2f_130a.lef` | ISCAS, large | `2a2dc1d51acf` |
| lefs | `ts5n28hpcplvta64x64m2f_130a.lef` | ISCAS, large | `08e4ce3af257` |
| lefs | `ts5n28hpcplvta64x80m2f_130a.lef` | ISCAS, large | `7febf4e0709e` |
| lefs | `ts5n28hpcplvta64x88m2fw_130a.lef` | ISCAS | `adc2a23ada3c` |
| lefs | `ts5n28hpcplvta64x8m2f_130a.lef` | ISCAS, large | `4330b39a607a` |
| lefs | `ts5n28hpcplvta64x92m2fw_130a.lef` | ISCAS | `dcbce42ad7bd` |
| lefs | `ts5n28hpcplvta64x96m2fw_130a.lef` | ISCAS | `830e52815739` |
| lefs | `ts5n28hpcplvta8x128m2f_130a.lef` | ISCAS, large | `88ec0fae0add` |
| lefs | `ts5n28hpcplvta8x144m2f_130a.lef` | ISCAS, large | `0594837c4369` |
| lefs | `ts6n28hpcplvta16x128m2f_130a.lef` | ISCAS, large | `49713bf17114` |
| lefs | `ts6n28hpcplvta2048x32m8sw_130a.lef` | ISCAS | `24df89ebcf06` |
| lefs | `ts6n28hpcplvta512x2m8f_130a.lef` | ISCAS, large | `3263adb07215` |
| itf | `cln28hpc+_1p09m+ut-alrdl_6x2z_typical.itf` | ISCAS, large | `9e49bfb6eb85` |
| mapping | `tsmcn28_9lm6X2ZUTRDL.star2def.map` | ISCAS, large | `5411ff854dc6` |
| lefs | `ts5n28hpcplvta1024x32m8fw_130a.lef` | large | `b3c7ce55f389` |
| lefs | `ts5n28hpcplvta128x144m2fw_130a.lef` | large | `f81cccb0b49a` |
| lefs | `ts5n28hpcplvta256x144m2fw_130a.lef` | large | `a65b41f188cf` |
| lefs | `ts5n28hpcplvta512x64m4fw_130a.lef` | large | `3254b24d41c2` |
