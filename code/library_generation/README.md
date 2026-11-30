# Library generation

## Inputs and geometry

`../build.sh` compiles `process_dump`, `base_characterize`,
`paired_characterize`, `fallback_characterize` and `same_section_2d`.
`../run.sh` runs the process-to-captab pipeline. All paths are passed as argument
vectors, including paths containing spaces; no shell command is interpolated.

Supply a planar ITF understood by the included parser, nominal routing widths,
and a solver JSON configuration. Coordinates and widths are in **um**. ITF
layers are listed top to bottom; comments use `$`. The included
`synthetic.itf` is an invented two-metal **vacuum** process for an inexpensive
software/solver demonstration. `layered.itf` adds dielectric interfaces and is a
separate, more expensive exploratory input; it is not a validated foundry stack.
The width map has one `LAYER WIDTH_UM` entry per routing layer, using the same
case-sensitive layer names as the ITF.

The adapter supports disjoint, axis-aligned rectangular conductor cross
sections and nonoverlapping horizontal dielectric slabs with positive relative
permittivity. The inherited etch transformation is retained. No trapezoidal,
spatially varying dielectric or 3-D end-effect model is implied. The original
ITF parser stores some process fields as single precision; serialized geometry
therefore preserves its resulting decimal values.

The target conductor is first; same-layer neighbors and a selected interlayer
wire follow. Environment planes remain in the geometry at zero potential.
They share the substrate's reference potential and need no distinct matrix
columns. `observed_count` selects the required prefix of electrodes. The
100-um-wide context planes come from the adopted construction. Configure
`half_width` larger than both the context planes and all sampled wires;
the default is 60 um. `background_er` in the solver JSON sets the exterior
material; set it consistently with your ITF, since BACKGROUND_ER is not
automatically propagated through the geometry protocol. Wires must be strictly inside the domain and above
`ground_z`. A substrate rectangle is added at that height.

FasterCap models open exterior space with finite substrate/slab widths.
Raphael uses a finite RC2 window. These boundaries and the numerical algorithms
are not identical to one another or to the original private solver. Check
window/segment/grid sensitivity for your process before using a production
library. Synthetic workflow verification does not establish a universal error
bound.

## Configuration and execution

Copy an example backend JSON and set `executable` to an absolute path, a
`./relative/path` relative to the JSON file, or a command found on PATH.
Use `--threads 1` initially; it controls concurrent external processes, each
with one OpenMP thread. A timeout applies to each external invocation.

```bash
bash ../build.sh --build-dir ../../ircx-build
bash ../run.sh --build-dir ../../ircx-build \
  --itf examples/synthetic.itf --width-map examples/nominal_widths.map \
  --solver-config examples/fastercap.json \
  --samples-per-family 1 --validation-count 1 --threads 2 \
  --output ../../synthetic-run
```

`fastercap.json` selects collocation, native 2-D mode, Jacobi preconditioning,
1% final matrix-change criterion and initial segment length at most 0.5 um.
The segment bound is important for long reference planes. The adapter verifies
the last complete matrix and final convergence report; it rejects missing,
nonfinite matrices and nonphysical target-row coefficients. Only the target row
enters the library, matching the original solver contract. Sign/row-sum defects
in auxiliary rows are recorded in `matrix_diagnostics` and retained solver
logs; they are not used as target labels. This is not a claim that the entire
computed matrix is physically admissible. Matrix-change convergence alone is not
an absolute accuracy guarantee. Do not silently relax gates to make a failing
process pass; inspect the retained decks, boundaries and logs.

`raphael.json` selects RC2 with unit scale 1e-6, explicitly grounded environment
and substrate conductors, and successive requested grids. It accepts only a
complete matrix and target-row relative change within `accuracy`. Each grid
run disables internal regrids so the recorded comparison is explicit. The
interface follows the T-2022.03 reference commands, but has **not** been tested
against an installed Raphael. Its executable/license must be supplied by the
user. The proprietary manual is not redistributed.

The `private` protocol is documented [here](solver_interface/README.md).
External solver implementations are never compiled into the public tools.

## Outputs and failure behavior

The run directory contains process conversion logs, normalized process JSON,
deterministic requests, raw coefficient rows, per-case solver records and
quality sidecars. `run.json` records input, source, build, executable and final
table identities. `build.sh` records the compiled source identity; `run.sh`
rejects a stale build. The run is not resumable at the pipeline level; use a new
output directory after fixing a problem. Identical requests within a run are
cached with configuration and executable identity.

All base rows must be present, finite and nonnegative, with positive total.
The paired packer preserves the adopted consistency gate and explicit rejected
rows: maximum 1% relative total decrease/clipping and maximum rejected fraction
0.0001. The rejection count is never disguised as a solved sample. Tiny
synthetic sets effectively allow no rejected paired rows. Both tables are
staged before the final `library/` rename, so a failed run cannot be mistaken
for a published library. `--with-fallback` adds the third table before that
rename. Preserve `run.json` and quality records with a generated library.

The packed base table stores ground followed by nonnegative mutual couplings
in fF/um. Paired ground/lateral attenuation ratios are dimensionless; the new
interlayer coupling is fF/um. The adopted V1 ground convention includes the
crossing environment contribution. No later separate-crossing V2 table is
substituted.

## Sampling and the paper

The frozen base/paired training seeds are `2026102601` / `2026103001`;
convenience validation seeds are `2026102602` / `2026103002`.
`--validation-count` generates independent geometry requests, **not solved
validation labels or an accuracy report**. The paper's later validation uses
seed `2026110302`, four candidates per family, and excludes three earlier
sample sets. Generate those requests separately:

```bash
python3 -B paper_validation.py --help
python3 -B generate.py --help
```

The paper reports 433,923 accepted base rows and 650,879 accepted paired rows,
from 1,084,842 requests. Original process data and private field solving are
needed to reproduce their values and hashes. The 42.9663 CPU-hour cost is an
archived batch-based projection for that original solver, not an estimate for
FasterCap or Raphael. `evidence/` and `provenance/` retain the original records.

For lower-level use, `generate.py` exposes process conversion, sampling and
packing. The C++ drivers use `CAPTAB_SOLVER_CONFIG`, `CAPTAB_SOLVER_ADAPTER` and
optionally `CAPTAB_PYTHON`; `run.sh` sets these automatically. Use the top-level
pipeline unless you need to inspect one stage.
