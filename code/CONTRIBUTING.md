# Contributing

Use C++20, Python 3.11's standard library and CMake 3.20 or later. Keep builds
and solver runs outside the source tree. Code should be portable across Linux
paths, including spaces; use argument arrays rather than shell interpolation.
Do not add solver implementations, binary dependencies, process/design data
without redistribution rights, credentials or machine-specific paths.

Format authored C++ with clang-format 18 using `.clang-format`, and Python
with Black 24.10 using `pyproject.toml`. Do not reformat generated parser or
third-party sources. Regenerate parser files only when the grammar changes,
and record the generator versions and resulting behavioral changes.

For numerical changes, add a regression that exercises a meaningful independent
property or an observed failure. Keep units, Maxwell sign conventions, sampling
seeds and table formats explicit. Never substitute test fixtures for solver
measurements. Preserve failed convergence records; numerical acceptance gates
are part of the algorithm and must not be relaxed without an explained study.

```bash
python3 -B tools/release.py manifest
bash run_checks.sh
bash build.sh --build-dir ../ircx-asan --sanitize --jobs 4
```

For a real solver change, also run the public synthetic case with that solver
and record its version, executable identity, configuration and all outputs.
A passing protocol test does not validate a solver's numerical accuracy.
Update paper correspondence and provenance when an adopted algorithm changes.
Rebuild the manifest after final edits, then produce a new archive filename.
