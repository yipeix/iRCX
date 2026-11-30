# Standalone full-chip extraction and lookup kernels

The adopted numerical code builds without a host EDA framework. `fullchip/`
contains the standalone extractor, its layout boundary and generated ITF parser;
`include/` contains the shared table and geometry kernels. The external
OpenROAD/OpenDB reader imports LEF/DEF without computing RC values.

For paper reproduction, run `bash reproduce.sh` from the project root with the
process directory, OpenROAD executable and a new output directory. It fills the
configuration and environment from the frozen provenance, builds `ircx_extract`,
and checks complete outputs. See [the data guide](../data/paper/README.md).

| File | Role |
| --- | --- |
| `include/PatternCapacitanceTable.hpp` | Base pattern parsing and local interpolation |
| `include/FinitePatternTable.hpp` | Paired table parsing and interlayer correction |
| `include/GeometricCouplingScale.hpp` | Geometric coupling coordinate/integral |
| `include/RankedNeighbors.hh` | Same-layer neighbor ordering |
| `include/FiniteNeighbors.hh` | Interlayer candidate intervals |
| `query/representation_query.cpp` | Standalone query executable |
| `query/DirectPatternTable.hpp` | Supplementary direct-label control |

After `bash build.sh` from the project root:

```bash
../ircx-build/query base /path/patterns.captab /path/base.samples /path/base.out
IRCX_FINITE_INTERPOLATION=kernel_coordinate \
  ../ircx-build/query ratio /path/finite.captab /path/finite.samples /path/ratio.out
```

The query executable reports unsupported/missing cases explicitly. Reuse the
request syntax emitted by the samplers; inspect its `--`-free positional usage
message when invoked without arguments. Set `OMP_NUM_THREADS` for query
parallelism. Tiny tables may lack enough neighbors for a local fit and are
intended for pipeline checks, not full interpolation accuracy validation.

The full-chip executable accepts `--config CONFIG.json --layout LAYOUT.jsonl`.
It requires `IRCX_MULTI_MODE=prebuilt`, `IRCX_PATTERN_TABLE` and
`IRCX_PATTERN_GRID`; the adopted paper run additionally supplies
`IRCX_FINITE_TABLE` and the settings in `provenance/adopted_configuration.json`.
See [the interchange specification](fullchip/README.md) for a custom reader.
No field solver is linked into this extraction executable.
