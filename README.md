# Compilers

## Team

- Name of member 1
- Name of member 2

## Contents

- `handouts/`: the handout of each practical.
- `shared/`: modules used by several practicals.
- `p0_sample/`: example program.
- `p1_preprocessor/`: pre-processor.
- `p2_scanner/`: scanner.
- `p3_parser/`: parser. Its language files are in `p3_parser/languages/`.
- `p4_compiler/`: the three practicals in a row (bonus).
- `scripts/`: the test script.

Each practical has its main program (`main.c`), its modules (`src/`), its tests (`tests/`) and its documentation (`docs/`).

## Build and test

```
cmake -S . -B build
cmake --build build
python3 scripts/run_tests.py
```
