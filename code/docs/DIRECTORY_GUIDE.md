# Artifact directory guide / 发布目录

Paths below start at the extracted `ircx-paper-code/` root (the author's local
`code/` directory). Start with [README.md](../README.md) or
[README_zh.md](../README_zh.md); use [USER_INPUTS.md](USER_INPUTS.md) to prepare
external inputs.

```text
ircx-paper-code/
├── README.md / README_zh.md      English / Chinese quick start
├── LICENSE / NOTICE             Personal BSD-3-Clause; third-party notices
├── CITATION.cff                 Citation metadata
├── CMakeLists.txt               Independent build entry
├── build.sh                     Compile and test public tools
├── run.sh                       Generate a new captab with an external solver
├── reproduce.sh                 Rebuild paper iRCX SPEFs and verify results
├── run_checks.sh                Source/data boundary and software checks
├── data/paper/
│   ├── captab/                  Four original numerical lookup tables
│   ├── def/                     Thirteen original routed layouts
│   ├── baselines/openrcx/       Thirteen complete original baseline SPEFs
│   │   ├── README.md            Design/top/output mapping and comparison notes
│   │   └── index.json           Full hashes, byte counts and original run IDs
│   ├── reference/               Complete archived native comparison observations
│   │   └── spef/               Thirteen complete original StarRC reference SPEFs
│   │       ├── README.md       Reference/DEF/OpenRCX/iRCX mapping and units
│   │       └── index.json      Original reference hashes and byte counts
│   ├── expected_outputs.json   Adopted iRCX full-output identities and RC counts
│   ├── required_process_files.json  External inputs: names/hashes/order only
│   └── manifest.json           Dataset hashes and byte counts
├── library_generation/         Sampling, characterization and captab packing
│   ├── examples/               Synthetic processes/configs and recorded solves
│   └── solver_interface/       External solver protocol; declaration headers
├── parasitic_extraction/
│   ├── include/                Public table/interpolation kernels
│   └── fullchip/               Independent layout-to-RC extraction implementation
├── tools/                      Build, OpenDB import, analysis and packaging tools
├── tests/                      Regression and interface tests
├── evidence/                   Original experiment observations and summaries
│   └── paper_tables/           Frozen manuscript table inputs
├── provenance/                 Source origins, paper binding, validation records
├── docs/                       Input requirements and paper correspondence
└── MANIFEST.json               Hash of every other released file
```

`data/paper/` holds the actual paper data, `evidence/` explains experimental
results, and `provenance/` identifies their origins and verification. Keeping
these roles separate lets a reader find a design without searching source code.
The existing data paths stay stable across the OpenRCX and StarRC additions.

Generated builds and runs live **outside** this tree. For the documented
`--output ../paper-reproduction` command:

```text
../paper-reproduction/
├── cases/<design>/layout.jsonl
├── cases/<design>/spef/<top>_typical_25C.spef
├── cases/<design>/import.log
├── cases/<design>/extraction.log
├── native-statistics.json
├── paper-tables.log
└── run.json
```

For each design, compare the newly extracted file above with the supplied
`data/paper/baselines/openrcx/<design>.spef` and the StarRC reference
`data/paper/reference/spef/<design>.spef`. Their RC networks represent different
methods and are not expected to have equal hashes. The reproduction command
checks the new **iRCX** file against `expected_outputs.json`, then reanalyzes the
archived paper comparisons. The [baseline guide](../data/paper/baselines/openrcx/README.md)
lists exact top names, including NVDLA and BlackParrot.
The [StarRC guide](../data/paper/reference/spef/README.md) explains the reference
identity and the fF/pF conversion. [DOWNLOAD.md](DOWNLOAD.md) explains how to
assemble the complete archive from its GitHub Release parts.

Original field-solver numerical implementation and compiled libraries are
absent. The three `FDM*.hpp` compatibility headers contain declarations and
elementary geometry types only. All third-party process files and installed
EDA/field-solver executables stay outside the artifact.
