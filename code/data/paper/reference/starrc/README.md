# Golden Reference Command Template & SPEF Comparison

Commercial golden reference netlists (`.spef`) and licensed T28 PDK files are
not redistributed in this repository. Instead, this directory provides:

1. **`cmd.template`**: The exact StarRC command configuration used to extract
   the golden reference SPEF netlists (with zero coupling thresholds,
   `COUPLE_TO_GROUND : NO`, `REDUCTION : NO`, and `EXTRACTION : RC`).
2. **`run_starrc_golden.sh`**: Resolves your local T28 LEF and layer-mapping
   files (`--process-root`) and `.nxtgrd` file (`--nxtgrd`), generates
   per-design `cmd.<case>` files from `cmd.template` for the 13 bundled routed
   `DEF` files in `data/paper/def/`, and runs `StarXtract` when available.
3. **`compare_with_golden.sh` / `tools/compare_spef.py`**: Directly compares
   both the iRCX SPEF (extracted using our bundled `captab` files in
   `data/paper/captab/`) and the bundled OpenRCX SPEF
   (`data/paper/baselines/openrcx/<case>.spef`) against your Golden StarRC SPEF,
   reporting per-net ground capacitance MAE, net-total capacitance MAE, and
   inter-net coupling capacitance MAE.

## Step 1: Generate iRCX SPEFs from the bundled `captab`s

```bash
bash reproduce.sh \
  --process-root /path/to/your/licensed/T28 \
  --openroad /path/to/openroad \
  --output ../paper-reproduction \
  --cases s713
```

## Step 2: Generate `cmd.<case>` (and Golden SPEF with StarRC)

```bash
bash data/paper/reference/starrc/run_starrc_golden.sh \
  --process-root /path/to/your/licensed/T28 \
  --nxtgrd /path/to/cln28hpc+_1p09m+ut-alrdl_6x2z_typical.nxtgrd \
  --output ../golden-starrc \
  --cases s713
```

## Step 3: Compare iRCX SPEF and OpenRCX SPEF against Golden StarRC SPEF

```bash
python3 -B tools/compare_spef.py \
  --case s713 \
  --golden ../golden-starrc/s713/s713.spef \
  --ircx ../paper-reproduction/cases/s713/spef/s713_typical_25C.spef \
  --openrcx data/paper/baselines/openrcx/s713.spef
```
