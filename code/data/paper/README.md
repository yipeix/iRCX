# Original paper inputs and reproduction

## Included data

`manifest.json` binds the data with SHA-256 and byte counts. Four unmodified
captabs, 13 unmodified DEFs, 13 complete OpenRCX SPEFs and 13 complete StarRC
reference SPEFs are checked against the original adopted records. The captabs are numerical lookup data; they contain
no solver program. See the [directory guide](../../docs/DIRECTORY_GUIDE.md) and
[user input checklist](../../docs/USER_INPUTS.md).

| Path | Contents |
| --- | --- |
| `captab/patterns.captab` | 433,923 accepted base configurations, adopted V1 |
| `captab/finite.captab` | 650,879 accepted paired configurations, adopted V1 |
| `captab/lef_grid192.captab` | Nominal-width fallback grid |
| `captab/fresh_sym5.captab` | Legacy table required by process initialization |
| `def/` | s713, s1238, s1488, s5378, s9234, s13207, s15850, s35932, s38417, s38584, NVDLA, Ariane, BlackParrot |
| `baselines/openrcx/*.spef` | All 13 complete, unmodified OpenRCX SPEFs from the adopted explicit-mode baseline |
| `baselines/openrcx/index.json` | Per-design baseline paths, tops, units, hashes, original run identities and fresh iRCX output paths |
| `reference/spef/*.spef` | All 13 complete, unmodified StarRC reference SPEFs used by the paper |
| `reference/spef/index.json` | Exact reference identities, tops, units, DEF/OpenRCX paths and fresh iRCX output paths |
| `reference/*/names.csv` | Per-design dictionary of reference net names |
| `reference/*/{ircx,openrcx}.nets.csv` | All native matched net totals/ground values in fF and original total errors |
| `reference/*/{ircx,openrcx}.pairs.csv` | All native matched ordered coupling-pair errors, sorted by dictionary IDs |
| `reference/endpoint_slack.csv` | Complete ten-design setup/hold endpoint/path-group reference and test slack, ps |
| `reference/provenance.json` | Original SPEF/run/inventory/report identities and released population identities |
| `expected_outputs.json` | Original full SPEF identities and RC-record counts for 13 designs |
| `required_process_files.json` | Exact external LEF/ITF/map identities and per-design input order |

Native coupling errors use the victim's reference total capacitance as the
denominator. The native text reports store errors to 0.001 percentage points;
that precision is retained. The separately computed native mean/std summaries
can differ from a reaggregation of rounded rows by 0.001 percentage points.
The analyzer enforces that bound and lists every such rounding difference. Native populations are never intersected or filtered
for the main result. The separate common-pair result is computed by intersecting
the two sorted ordered-pair lists. Ground errors are recomputed from the stored
reference and test ground values. Design-level averages remain unweighted.
These compact projections retain every compared observation. Complete OpenRCX
and StarRC SPEFs are also included for independent inspection and comparison.
StarRC supplies the reference denominator in the paper's error tables; OpenRCX
is the comparison method. Their capacitance units differ: **1.0 FF** in StarRC,
**1 PF** in OpenRCX. See the [reference guide](reference/spef/README.md).
`tools/analyze_paper.py` reads the archived CSV observations; it does not perform
a new raw-SPEF comparison. Commercial tools and process models remain external.

## Run

From the artifact root:

```bash
bash reproduce.sh --process-root /path/to/licensed/process \
  --openroad /path/to/openroad --output ../paper-reproduction --threads 64
```

Repeat `--process-root` when the exact inputs are spread across directories.
Missing or different process files fail preflight with filenames and expected
hash prefixes; they are never silently replaced. Standard-cell and macro LEFs,
the original ITF and layer map are required. Timing `.db` libraries are not
needed for this extraction. Process files are external, not supplied by the
project's BSD license.

Use `--cases s713` for a quick first run. Use `--threads` for extraction threads,
`--jobs` for build parallelism, and `--timeout` for a per-stage deadline (default
14,400 seconds). Changing thread count does not constitute a reproduction of
paper runtime measurements. The project root, build directory and new output
directory must be separate. Paths containing spaces are supported.

The 17 captab/DEF inputs total 2,181,861,303 bytes. Reference projections add
further data; the 13 OpenRCX SPEFs add 4,182,020,612 bytes (about 4.18 GB).
The 13 StarRC reference SPEFs add 21,192,705,735 bytes (about 21.19 GB).
The complete release is distributed in numbered ZIP parts; follow the
[download guide](../../docs/DOWNLOAD.md) to assemble and verify it.
Large designs require a server: BlackParrot has about 21.6 million
resistors and 207 million capacitance records. Allow at least 100 GB free working
disk for retained layouts, SPEFs and builds. Final validation used 64 extraction
threads on a shared dual AMD EPYC 9654 server. BlackParrot's complete command
took 50 min 1.83 s and peaked at 268,863,212 KiB (256.4 GiB) RSS as reported by
GNU time. Plan for at least 384 GiB RAM for the full suite. Start with s713 on a
smaller machine. Exact stage times, output identities and resource records are in
`../../provenance/reproduction.json`; the paper's controlled runtime measurements
remain separately preserved in `../../evidence/runtime.json`.

All 13 complete SPEFs, native statistics and table checks passed with the
unchanged extraction implementation, relocated to a directory containing spaces.
The historical full-run source/data identities are preserved; the later OpenRCX
packaging extension has a separate `../../provenance/openrcx_release.json` record.
The subsequent StarRC data-only extension is recorded in
`../../provenance/starrc_release.json`; it does not rerun the historical extraction.
This validation
also checks that source, data and external process inputs remain unchanged
throughout the command.

## Outputs and success conditions

- `cases/<design>/layout.jsonl`: OpenDB-derived layout interchange, integer DBU.
- `cases/<design>/spef/<top>_typical_25C.spef`: newly computed RC network.
- `cases/<design>/{import,extraction}.log`: real tool output, retained on failure.
- `native-statistics.json`: per-design/method ground, total, coupling,
  common-pair and endpoint statistics recomputed from complete observations.
- `paper-tables.log`: aggregate and published-table consistency checks, including
  WNS/TNS/NVP differences recomputed from `evidence/timing_observations.csv`.
- `run.json`: stage results, input/source/executable identities and final status.

Complete SPEF comparison ignores only DATE/VENDOR metadata and backslash name
escapes already normalized by the paper analysis. All remaining lines, units,
connections, numerical resistance/capacitance values and record counts must
match the original. A mismatch fails; an approximate aggregate match is
insufficient. A failed run keeps its logs and is never marked verified. Timeouts
terminate the stage's subprocess group.

The independent OpenROAD boundary is covered by a real synthetic LEF/DEF test
before design extraction. It checks endpoint extensions, reverse wire direction,
RECT patches, vias, mirrored pins, special-wire rectangles, isolated ports and
nondefault wire widths continued through vias. Unsupported non-Manhattan routes
and multirectangle signal vias fail explicitly. The original extraction model's
special-wire treatment is retained; this is not a general signoff extractor.

## What the command establishes

The command rebuilds and re-extracts the released designs from the original
captabs and authorized process inputs. It then reanalyzes the paper's archived
native comparisons and endpoint observations. Full matching extraction output
connects those archived comparisons to the new run.

It does not regenerate reference/other-method SPEFs, run PrimeTime or reproduce
the private solver's characterization cost. Runtime, model ablations,
interpolation studies and dimensional experiments retain their original records
in `../../evidence/`; `check_evidence.py` checks their reported arithmetic.
Alternative-solver characterization is a separate workflow with separate logs.
No private solver implementation or compiled solver library is required or
included; Raphael execution has not been validated.

To check and reanalyze the data alone, without process files or OpenROAD:

```bash
python3 -B tools/paper_data.py
python3 -B tools/analyze_paper.py --output ../paper-statistics.json
```
