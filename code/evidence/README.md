# Experimental evidence

These are exports of the existing measurements. Source locations, original
SHA-256 values and selection/redaction steps are in
`../provenance/evidence_sources.json`. Exact copied files have bindings in
`../provenance/source_files.json`. The export keeps the two methods in the
current paper, all designs, unfavorable metrics, failures and native populations.

`python3 -B tools/check_evidence.py`, from the artifact root, checks the released
summary data. It recomputes means and projection arithmetic; it does not rerun
field solving, native SPEF comparisons or static timing analysis.

- Capacitance CSVs contain method-native matched populations. Coupling error
  divides by the victim net's reference total capacitance. `common_pairs.json`
  records a separate common-population comparison.
- `timing_observations.csv` retains all 30 native reference/iRCX/OpenRCX QoR
  observations; the checker recomputes all 120 signed WNS/TNS/NVP differences.
- Timing CSV entries are signed native summary differences or endpoint metrics.
  The WNS/TNS/NVP comparisons take absolute differences before averaging designs.
- `pattern_ablation.json` retains per-design ground/total results for every
  reported one-factor ablation. Library-size and direct-label controls retain
  their original denominators and field-solve counts.
- `characterization.json` contains the 200-entry batch measurements and the
  43 CPU-hour extrapolation; the different full-budget solve counts in
  `library_budget.json` exclude the 40 rejected paired requests.
- `dimension.json` and `controlled_dimension.csv` describe the controlled
  homogeneous fixtures. `dimensional_runs/` includes the original solver text
  logs, numeric matrices and timing/status records: 12 successful 3-D runs,
  six original 2-D target responses, and four failed FasterCap 2-D attempts.
  `synthetic/` contains the public, invented homogeneous input geometries.
- `full_stack_attempt.json` records the separate full-stack attempt. The process
  returned but failed its convergence screen. Its time/memory are an observed
  unsuccessful attempt, not a valid 3-D characterization-cost sample.
- `paper_tables/` freezes the numerical/prose inputs used by the current main
  manuscript. These excerpts are traceability material, not a standalone LaTeX
  manuscript distribution.

For a reader with FasterCap installed, one of the controlled 3-D inputs can be
run with the recorded flags (from the artifact root):

```bash
/path/to/FasterCap -b evidence/synthetic/W20/L2/wires.lst -g -ap -a0.0025
```

Use tolerances 0.01, 0.005 and 0.0025 for the three reported refinement levels;
the 2, 10 and 40 um cases use W20, and the extra boundary check is W40/L10.
The declared C++ target `same_section_2d` consumes
`evidence/synthetic/W20/section_target_input.txt`; it requires an external
provider and otherwise fails with the same missing-solver error. No newly run
solver is certified numerically equivalent by these example commands.

Original captabs, all 13 routed DEFs, and complete native net/pair/endpoint
projections are now in `../data/paper/`. `tools/analyze_paper.py` recomputes their
statistics, and `reproduce.sh` first generates and verifies complete new SPEFs.
All 13 original StarRC reference SPEFs are included in
`../data/paper/reference/spef/`; the OpenRCX outputs are in
`../data/paper/baselines/openrcx/`. Original process LEF/ITF, commercial tools and
timing libraries remain external. This evidence directory also preserves experiments
that the one-command extraction workflow does not rerun.
