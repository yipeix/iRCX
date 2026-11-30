# External 2-D solver interface

`Solver2D.hpp` and `external_backend.cpp` serialize geometry and launch the
Python adapter through `posix_spawnp`, with no shell. They implement no field
solver. `FDM2D.hpp` is an archived declaration-only compatibility boundary;
`FDMConductor.hpp` and `FDMDielectricLayer.hpp` are plain geometry data types.
No FDM2D implementation or compiled private dependency is distributed.

## Request schema

```json
{
  "schema": 1,
  "length_unit": "um",
  "dielectrics": [[0.0, 1.0, 3.9]],
  "conductors": [[-0.1, 0.2, 0.1, 0.3], [0.3, 0.2, 0.5, 0.3]],
  "observed_count": 2
}
```

Each dielectric is `[bottom, top, relative_permittivity]`; each conductor is
`[left, bottom, right, top]`. The target is index zero. All other conductors are
at zero potential when evaluating the target row. `observed_count` selects a
nonempty prefix; remaining conductors are grounded environment geometry and
must still participate in the field solution. If omitted, all conductors are
observed. The adapter adds the configured substrate reference plane.

Full external matrices are checked for completeness and finite values. Physical
sign/row-sum acceptance applies to the target row actually used as a label.
Nonphysical auxiliary rows are recorded separately and never substituted for
the target row.

The required response is the target's Maxwell row `[C00, C01, ...]`, of length
`observed_count`: positive diagonal, nonpositive mutual entries, finite values,
and nonnegative row sum within the stated rounding screen. A missing response,
nonzero process exit, timeout or invalid target row is a failure, never zero
capacitance. FasterCap F/m output is multiplied by 1e9; Raphael RC2 F/(1e-6 m)
output is multiplied by 1e15 to obtain **fF/um**.

## Private provider

Configure `backend: "private"` and the path of a separately installed provider.
The adapter calls:

```text
provider /absolute/request.json /absolute/provider-response.json
```

The provider must create the second file only after a successful solve:

```json
{
  "schema": 1,
  "capacitance_unit": "fF/um",
  "converged": true,
  "maxwell_row": [0.1, -0.02]
}
```

The numbers above explain the schema only. They are not measured data or a
replacement solver. The provider must solve all supplied geometry and return
only the requested row prefix. Its own ground/boundary controls must be
consistent with the process; a private provider is responsible for its
numerical convergence report. Keep it outside this repository. Launch through
a separate executable even if the implementation internally uses a private
library; nothing private is linked into the distributed C++ programs.

## Direct adapter use

```bash
python3 -B library_generation/solve.py \
  --config /absolute/resolved-backend.json \
  --input /absolute/section.json --output /absolute/new-row.txt
```

Direct configurations require an absolute executable and `work_dir`; the
pipeline resolves these automatically. The output row file must not already
exist. Each case directory retains request, deck, log and `result.json` or
`failure.json`. Backend options are in the example configurations and
`solver_geometry.py`. An interprocess file lock prevents duplicate simultaneous
solves for the same case. Timeout cleanup terminates the solver process group.

Raphael's command and output parser are unverified against a real installation.
FasterCap's native 2-D format is documented by its upstream manual. Test with
your installed version and inspect retained logs before large runs.
