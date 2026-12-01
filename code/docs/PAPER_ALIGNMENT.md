# Current manuscript, implementation, and release scope

The bound manuscript is `overleaf-online/main.tex`, titled
*iRCX: High-Accuracy Open-Source Parasitic Extraction with a Million-Scale 2-D Pattern Library*. `../provenance/paper_version.json` records its exact SHA-256 and included
table/paragraph inputs. Section labels remain stable if page numbers change.
Packaging does not modify the manuscript.

The paper configuration is pinned by **`paper-v1-20261103`**, at the same commit
as release **`v0.3.1`**. [PAPER_VERSION.md](PAPER_VERSION.md) records the frozen V1
selection and how the standalone reproduction flow avoids the later workspace
default. [paper_release.json](../provenance/paper_release.json) binds the original
configuration, four captabs, source identities and 13 verified output identities.

## Method correspondence

Paths in the table are relative to the artifact root. Under the extractor,
`cap/` below abbreviates
`parasitic_extraction/include/`.

| Paper claim/location | Released implementation | Evidence or check |
| --- | --- | --- |
| Section III-A, `eq:pattern-geometry`: at most three neighbors per side, individual widths/gaps and layer contexts | `library_generation/scripts/sampling.py`; `cap/RankedNeighbors.hh`; `cap/PatternCapacitanceTable.hpp` | Frozen seeds and 8 um table window; sampling checks; `evidence/neighbor_sensitivity.json` |
| Section III-A: one parallel wire on an adjacent layer | `library_generation/scripts/finite_sampling.py`; `cap/FiniteNeighbors.hh`; `cap/FinitePatternTable.hpp` | Adjacent-layer/domain tests and interval-selection tests |
| Section III-B: etch-adjusted target and neighbor geometry | `library_generation/src/EtchGeometry.hpp`; base and paired characterization drivers; etch handling in both table classes | `evidence/pattern_ablation.json`, `noetch` variant |
| Section III-B, `eq:finite-coefficients`: base responses and with/without-wire ratios | `library_generation/src/finite_solver.cpp`; `library_generation/scripts/field_quality.py`; `cap/FinitePatternTable.hpp` | Original paired ground/lateral ratios clipped to [0,1], new coupling separate; 40 of 650,919 requested rows excluded by field consistency |
| Section III-C, `eq:geometry-coordinate`: width/offset/height coordinate eta | `cap/GeometricCouplingScale.hpp`, `geometricCouplingScale()` | Independent quadrature, symmetry and scale tests; `evidence/coordinates.json` |
| Section III-C, `eq:table-interpolation`: 64-neighbor local log fit and six interlayer quadratic terms | `cap/PatternCapacitanceTable.hpp`; `cap/FinitePatternTable.hpp` | Exact/mirrored/interpolated lookup and malformed/out-of-domain checks |
| Section III-D: process-only predetermined samples, no target layouts or reference fitting in library construction | `sampling.py`, `finite_sampling.py`, both packers and `generate.py` | Original seeds and sequence enforcement; rejection of foreign sample sequences |
| Section III-D: nominal-width one-neighbor fallback | `library_generation/fallback/` | Recorded `grid` invocation in the library README; original third-table hash retained |
| Section IV-A: routing patches merged into geometry, wire intervals | `parasitic_extraction/fullchip/core/module/topo/` and the OpenDB layout adapter | Real patch/extension/via tests; frozen full-SPEF identities; ISCAS has no routing patches and its ablation row remains unchanged |
| Section IV-B: lengths, reciprocal coupling and RC netlist assembly | `parasitic_extraction/fullchip/core/module/` (environment, parasitic and report modules) | Independent `ircx_extract`; complete SPEF comparison against adopted outputs |

The retained kernels and archived extraction records correspond to the adopted V1 configuration. Ground includes crossing-strip
capacitance as described in the current paper. The later V2 separate-crossing
library and later fine-grid solver do not define this release. No longitudinal
3-D end-effect correction is added.

## Experimental correspondence

| Current claim | Public evidence in this artifact | Check/interpretation |
| --- | --- | --- |
| 1,084,802 accepted configurations; projected 43 CPU hours | `evidence/characterization.json` | 433,923 base + 650,879 paired; 1,084,842 requests; 1,735,761 nominal requested field solves. Projection recomputed from 200-entry single-thread batches. |
| Nested library size and interpolation accuracy | `evidence/library_budget.json`, `library_budget.csv` | Fixed subsets and all 20,660 valid sections; retained direct-label controls distinguish per-sample from per-solve comparisons. |
| 2.44–187.89 s controlled 3-D runs versus about 0.023 s 2-D | `evidence/dimension.json`, `controlled_dimension.csv`, `synthetic/`, `dimensional_runs/` under `evidence/` | Twelve successful 3-D cases; original failed 2-D baseline attempts retained. This is a homogeneous-fixture comparison, not a validated 3-D process-library/full-chip baseline. |
| Local eta comparison: 6.88% to 3.42% total MAE | `evidence/coordinates.json` and exact current table | Directly solved base responses, same 20,660 valid sections, base-total denominator; does not include base lookup error. |
| Ten-design full-chip capacitance and timing | `capacitance_details.csv`, `total_capacitance_accuracy.csv`, `endpoint_slack_accuracy.csv`, `timing_details.csv` under `evidence/` | Full method-native populations; 22,643 nets per method, 548,806/383,336 ordered coupling pairs, 6,461 endpoints per check. Design averages are unweighted. |
| Comparable common-pair coupling | `evidence/common_pairs.json` | 359,084 common ordered pairs; distinct from the native populations in the main table. |
| NVDLA/Ariane/BlackParrot results | `evidence/large_designs.json` | Same adopted configuration; all three designs and both methods retained. Not labeled a held-out study. |
| Four pattern-model ablations | `evidence/pattern_ablation.json` | Ten ISCAS designs plus NVDLA and Ariane; all reported variants and adopted controls preserved. No invented benefit on patch-free ISCAS. |
| Extraction runtime | `evidence/runtime.json`, `evidence/paper_tables/extraction_runtime_two.tex` | Original one-thread values, three-run medians; not the library-build timing or a new runtime measurement. |

`reproduce.sh` rebuilds the independent extractor and generates a fresh complete
SPEF for each selected design from the bundled captab/DEF and external original
process inputs. Complete output identities retain all RC values, connections,
units and other lines except DATE/VENDOR and normalized name escapes. Recorded
validation outcomes are in `../provenance/reproduction.json`.

All 13 complete original OpenRCX SPEFs from the adopted explicit-mode baseline
are included under `data/paper/baselines/openrcx/`. Their raw hashes match the
original run records and the existing native-comparison provenance. The index
maps each DEF and top name to both the archived baseline and the fresh iRCX
output. These files are the comparison method, not the commercial reference.

All 13 complete original StarRC reference SPEFs are included under
`data/paper/reference/spef/`. Their raw SHA-256 values match the reference
identities already recorded in `data/paper/reference/provenance.json` and the
original adopted input record. The new index maps DEFs, tops, OpenRCX files and
iRCX output paths. StarRC uses 1.0 FF while the OpenRCX files use 1 PF.

`tools/analyze_paper.py` recomputes per-net, native ordered-pair, common-pair and
endpoint statistics from the complete projections under `data/paper/reference/`.
Native error rows and separately calculated native summaries are each printed
to 0.001 percentage points. Recomputed native mean/std may differ by 0.001 pp
at a rounding boundary; every such difference is listed explicitly in the
analysis output and bounded accordingly. Ground errors, MAE, population counts,
quantiles and endpoint checks retain their numerical comparison tolerances.
The final paper tables are additionally checked by `tools/check_evidence.py`,
which recomputes all 120 signed WNS/TNS/NVP differences from 30 released native
QoR observations in `evidence/timing_observations.csv`.

These stages do not rerun the reference extractor, OpenRCX or commercial STA.
Runtime, characterization cost, interpolation-budget and model-ablation studies
remain archived experiments whose arithmetic is checked. The private solver's
projected 43 CPU hours and reported original 64-thread build times are not new
measurements of FasterCap or Raphael. A solver substitution requires separate
numerical and performance validation.

## Publication wording to synchronize

The standalone release now contains layout ingestion, RC assembly and SPEF
writing in addition to library generation and interpolation. The current
manuscript's availability paragraph still links to the former host repository;
replace that link with the actual independent artifact URL after upload. No
remote URL or DOI has been invented and the manuscript was not edited here.

The original captabs, all 13 DEFs, all 13 OpenRCX baseline SPEFs and all 13 StarRC
reference SPEFs are released.
The original process LEF/ITF
and layer mapping remain external licensed inputs, identified by name/hash.
Reference and timing observations are released as complete compact projections;
commercial tools and timing libraries are not distributed. FDM2D implementation
and compiled code remain private. This distinction matters for claims of
one-command reproduction: the command rebuilds paper RC outputs with the
original tables and reanalyzes archived comparisons; it does not independently
regenerate every field/reference/timing measurement.

Suggested availability wording after an actual upload:

> The independent artifact includes pattern generation, external-solver
> characterization, table construction, interpolation, layout ingestion and
> full-chip RC extraction. Original capacitance tables, 13 routed DEFs, 13 complete
> OpenRCX baseline SPEFs, 13 complete StarRC reference SPEFs, complete
> native comparison populations and reproduction scripts are included. With
> separately supplied original licensed process inputs and OpenROAD, one command
> rebuilds the extractor, regenerates SPEFs and verifies them against the adopted
> paper outputs. Baseline and timing statistics are reanalyzed from archived
> observations. Field solvers are installed separately; the original private
> FDM2D implementation and compiled libraries are not distributed. Alternative
> solvers require separate characterization and validation.

## Newly added public interfaces

`library_generation/solver_geometry.py`, `solver_backends.py`, `solve.py` and
`solver_interface/external_backend.cpp` are new adapters, not the solver used
for the original paper results. `pipeline.py`, `build.sh` and `run.sh` add the
independent library workflow. `reproduce.sh`, `tools/odb_export.py` and the
standalone C++ entry point add full-chip reproduction without the former host.
The small public process exercises characterization without
using target layouts or reference values. Original evidence is unchanged;
new solver verification is recorded separately. Raphael validation was omitted
because no installation was available.
