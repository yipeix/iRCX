# Original OpenRCX baseline SPEFs / 原始基线

These are the **13 complete, unmodified OpenRCX SPEFs** used in the adopted
paper comparisons (the explicit-mode baseline). Each full-file SHA-256 matches
both the original successful run record and
[`../../reference/provenance.json`](../../reference/provenance.json).
They are archived results; this release addition does not claim a new OpenRCX run.

[`index.json`](index.json) gives all full hashes, sizes, SPEF units, top names,
original run/inventory/rules identities, DEF paths and corresponding new iRCX
output paths. The [dataset manifest](../../manifest.json) also checks every
SPEF during `reproduce.sh` preflight. Total SPEF size: **4,182,020,612 bytes**.
Original OpenROAD executable hashes and SPEF version headers are recorded in
[`provenance/openrcx_release.json`](../../../../provenance/openrcx_release.json).
The large-design build reports `GITDIR-NOTFOUND`; its executable hash is retained
without inventing an upstream revision.

## Pair the files

DEF and baseline filenames use the case identifier. The SPEF `*DESIGN` name is
its top module; NVDLA and BlackParrot have different case and top names. Paths
in the final column are relative to your reproduction output directory.

| Case | Bundled DEF | Bundled OpenRCX SPEF | Top / `*DESIGN` | Fresh iRCX output |
| --- | --- | --- | --- | --- |
| s713 | [`s713.def`](../../def/s713.def) | [`s713.spef`](s713.spef) | `s713` | `cases/s713/spef/s713_typical_25C.spef` |
| s1238 | [`s1238.def`](../../def/s1238.def) | [`s1238.spef`](s1238.spef) | `s1238` | `cases/s1238/spef/s1238_typical_25C.spef` |
| s1488 | [`s1488.def`](../../def/s1488.def) | [`s1488.spef`](s1488.spef) | `s1488` | `cases/s1488/spef/s1488_typical_25C.spef` |
| s5378 | [`s5378.def`](../../def/s5378.def) | [`s5378.spef`](s5378.spef) | `s5378` | `cases/s5378/spef/s5378_typical_25C.spef` |
| s9234 | [`s9234.def`](../../def/s9234.def) | [`s9234.spef`](s9234.spef) | `s9234` | `cases/s9234/spef/s9234_typical_25C.spef` |
| s13207 | [`s13207.def`](../../def/s13207.def) | [`s13207.spef`](s13207.spef) | `s13207` | `cases/s13207/spef/s13207_typical_25C.spef` |
| s15850 | [`s15850.def`](../../def/s15850.def) | [`s15850.spef`](s15850.spef) | `s15850` | `cases/s15850/spef/s15850_typical_25C.spef` |
| s35932 | [`s35932.def`](../../def/s35932.def) | [`s35932.spef`](s35932.spef) | `s35932` | `cases/s35932/spef/s35932_typical_25C.spef` |
| s38417 | [`s38417.def`](../../def/s38417.def) | [`s38417.spef`](s38417.spef) | `s38417` | `cases/s38417/spef/s38417_typical_25C.spef` |
| s38584 | [`s38584.def`](../../def/s38584.def) | [`s38584.spef`](s38584.spef) | `s38584` | `cases/s38584/spef/s38584_typical_25C.spef` |
| nvdla | [`nvdla.def`](../../def/nvdla.def) | [`nvdla.spef`](nvdla.spef) | `NV_NVDLA_partition_c` | `cases/nvdla/spef/NV_NVDLA_partition_c_typical_25C.spef` |
| ariane | [`ariane.def`](../../def/ariane.def) | [`ariane.spef`](ariane.spef) | `ariane` | `cases/ariane/spef/ariane_typical_25C.spef` |
| blackparrot | [`blackparrot.def`](../../def/blackparrot.def) | [`blackparrot.spef`](blackparrot.spef) | `bsg_chip` | `cases/blackparrot/spef/bsg_chip_typical_25C.spef` |

## Compare with iRCX

For example, from the artifact root after the documented s713 reproduction:

- Supplied baseline: `data/paper/baselines/openrcx/s713.spef`.
- Newly generated iRCX: `../paper-s713/cases/s713/spef/s713_typical_25C.spef`.

Load those files in a SPEF-aware comparison tool. Read `*NAME_MAP` and each file's
unit declarations; do not compare numeric name-map IDs or raw line positions
across methods. These OpenRCX files declare **1 PF** and **1 OHM**. Published
capacitance CSV values use **fF** (1 pF = 1000 fF). Respect the SPEF coupling
convention when computing net totals; reciprocal entries must not be treated
as distinct physical capacitors in a chip-wide total.

OpenRCX and iRCX are different extraction methods. Different segmentations,
internal node names, RC values and file hashes are expected. The one-command
workflow checks freshly generated iRCX against the adopted **iRCX** output
identity, not for equality to OpenRCX. Its comparison statistics are separately
recomputed from the archived complete CSV observations.

OpenRCX is the comparison baseline, **not the commercial reference** used in
the paper's percentage-error denominator. The complete StarRC reference SPEFs
are now included under [`../../reference/spef/`](../../reference/spef/README.md),
alongside the complete matched observations under `../../reference/`.
StarRC files declare **1.0 FF**, so convert units before comparing with these
**1 PF** OpenRCX files. The licensed tool is external.
`tools/analyze_paper.py` recomputes the paper's
statistics from those CSVs; it does not parse or compare these raw SPEFs.

## Verify locally

From the artifact root:

```bash
python3 -B tools/paper_data.py
```

This checks all bundled data, including every complete baseline SPEF. Reading
these outputs requires no PDK or OpenRCX executable. To independently regenerate
them, supply the original process, OpenRCX extraction rules and matching tool
settings; see [user inputs](../../../../docs/USER_INPUTS.md). Process rules,
licensed process payloads and solver binaries are not included here.
