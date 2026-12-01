# Compilers

## Team

- Name of member 1
- Name of member 2

## Contents

- `handouts/`: the handout of each practical.
- `common/`: modules used by several practicals.
- `p0/`: example program.
- `p1/`: pre-processor.
- `p2/`: scanner.
- `p3/`: parser. Its language files are in `p3/languages/`.
- `compiler/`: the three practicals in a row (bonus).
- `scripts/`: the test script.

Each practical has its main program (`main.c`), its modules (`src/`), its tests (`tests/`) and its documentation (`docs/`).

## Build and test

```
cmake -S . -B build
cmake --build build
python3 scripts/run_tests.py
```
