# Independent release review, 2026-11-21

Two read-only review passes covered the standalone numerical port, real LEF/DEF
reader, full-SPEF validation, workflow failure handling, bounded-memory release
scanner, complete native-population analysis, documentation and provenance.

Three Important issues were reproduced and resolved with regressions:

- A timed-out wrapper left child tools running. Each stage now starts a process
  session, kills its process group on timeout/interruption and waits for exit.
- Buffered SPEF writes could falsely succeed on a full filesystem. Explicit
  flush/close checks propagate failures; the `/dev/full` regression now fails
  extraction as required.
- A nondefault width could be lost after a via. The reader now selects the
  active NDR's rule for the destination layer; a real OpenROAD fixture verifies
  300 DBU width instead of the former incorrect 100 DBU default.

The reviewer found no unresolved Critical or Important issues after the fixes.
The native-summary 0.001-percentage-point rounding bound was independently
checked; larger mean errors and changes to strict MAE/ground/count/endpoint
comparisons were rejected. All 86 dataset entries had matching sizes, and all
13 original output/reference and external-input bindings were consistent.

The review did not duplicate the long extraction/data-hashing jobs. The final
13-design outcome, complete scan and archive audit are separate verification
evidence. Raphael execution and commercial baseline/STA regeneration were not
claimed. No numerical extraction model was replaced during the port.

A final QoR review checked all 30 raw timing-report hashes and all 180 numeric
observations using decimal arithmetic, including ns-to-ps conversion. All 120
signed differences matched, and all ten OpenRCX manifests bound the current
explicit baseline SPEFs rather than the historical baseline. The three evidence
tests passed independently. No new Important findings were identified.

A fresh review of the OpenRCX release extension passed all eight release tests,
checked all 13 baseline sizes/top names/units and original-run/comparison
bindings, and independently hashed the original and released s713/s38584 SPEFs.
All 86 previous dataset entries and all 85 external process checklist entries
were consistent. Three documentation paths were corrected to
`evidence/paper_tables/`. Original baseline executable hashes and version
headers are recorded in `openrcx_release.json`; a GITDIR-NOTFOUND header is not
replaced with a guessed commit. There were no Critical or Important findings.
The reviewer deliberately did not duplicate the full 4.18 GB hash pass or
13-design numerical run; full-copy hashes, a fresh s713 run and the unchanged
compiled source identity supply those respective checks. Final archive byte
verification is recorded separately beside the zip. No optional external tool
regeneration was performed or claimed.
