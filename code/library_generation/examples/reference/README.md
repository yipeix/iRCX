# Actual FasterCap example

This is the output of the public two-metal vacuum process, sampled with one
point per family. It is a workflow demonstration, not a technology model or a
reproduction of the paper's original private-solver results.

From the project root, install FasterCap separately and run:

```bash
bash build.sh
bash run.sh --itf library_generation/examples/synthetic.itf \
  --width-map library_generation/examples/nominal_widths.map \
  --solver-config library_generation/examples/fastercap.json \
  --samples-per-family 1 --validation-count 1 --threads 4 \
  --output ../repeated-synthetic-run
```

The recorded run used FasterCap 6.0.7 and produced 64 base rows and 32 paired
rows in 164.91 seconds with four workers. There were 126 distinct field solves
(two baseline requests reused cached results), no failed target solves and no
quarantined paired rows. This wall time is an example measurement on the
preparation machine, not a portable performance guarantee.

All solver requests, native 2-D input files, logs, target responses, raw
coefficient rows, quality records and both captabs are included. The table
hashes and solver binary hash are in `reproduction.json`. The exact original
executable is not distributed. A different build/version may produce different
rounding and convergence histories; compare numerical values and quality
records as well as hashes. Identical hashes are expected only when the complete
numerical environment agrees. This small set does not measure interpolation
accuracy on unseen patterns.

Three matrices contain sign defects in auxiliary neighbor-to-neighbor rows.
They are identified in each `result.json` under `matrix_diagnostics`, and the
full logs are retained. Those rows never enter the tables. All target rows
used by the characterization interface pass the strict sign/finite/reference
checks; the paired results also pass the original 1% consistency gates. No
claim of full-matrix physical admissibility is made.

`base-query.txt` and `finite-query.txt` are successful lookups of all training
requests through the compiled kernels. To repeat them:

```bash
OMP_NUM_THREADS=2 ../ircx-build/query base \
  library_generation/examples/reference/library/patterns.captab \
  library_generation/examples/reference/requests/base.samples /tmp/base-query.txt
IRCX_FINITE_INTERPOLATION=kernel_coordinate OMP_NUM_THREADS=2 \
  ../ircx-build/query ratio \
  library_generation/examples/reference/library/finite.captab \
  library_generation/examples/reference/requests/finite.samples /tmp/finite-query.txt
```

Paths in text metadata/logs are made portable with `${...}` placeholders.
Original case identifiers and original-file hashes are retained for provenance;
they do not describe hashes of the edited metadata. Final table bytes and
geometric deck bytes are unchanged. `backend.json` is a recorded resolved
configuration, not a ready-to-run local configuration; use the parent example
configuration and supply your executable path.

The source/build hashes in `run.json` identify the executed snapshot. Later
release changes are listed in `reproduction.json`: optional fallback rejection,
Raphael retry/cache handling, tests and documentation. The FasterCap geometry,
solver arguments, target-row checks and table-packing rules used here are retained.
