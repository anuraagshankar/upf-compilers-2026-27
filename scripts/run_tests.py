"""Runs the tests of every practical and prints which ones pass.

Build the programs first, then run this script:
    cmake -S . -B build
    cmake --build build
    python3 scripts/run_tests.py                     (all practicals)
    python3 scripts/run_tests.py p1_preprocessor     (only one)

Each test runs on a copy in build/tests/, where the actual results are left.
"""
import difflib
import shlex
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BUILD = ROOT / "build"
TIMEOUT = 10  # seconds
SCREEN = "screen.txt"  # everything the program printed

# For each practical: its program, its possible input files (a test has one of
# them), and for each expected file, the actual file it is compared with. Only
# the expected files a test has are compared.
PRACTICALS = {
    "p0_sample": {
        "program": "replace",
        "inputs": ["input.c"],
        "compare": {"expected.c": "input_out.c", "expected.txt": SCREEN},
    },
    "p1_preprocessor": {
        "program": "preprocessor",
        "inputs": ["input.c"],
        "compare": {"expected.c": "input_pp.c", "expected.txt": SCREEN},
    },
    "p2_scanner": {
        "program": "scanner",
        "inputs": ["input.c"],
        "compare": {"expected.cscn": "input.cscn", "expected.txt": SCREEN},
    },
    "p3_parser": {
        "program": "parser",
        "inputs": ["input.cscn", "input.c"],
        "compare": {
            "expected_p3dbg.txt": "input_p3dbg.txt",
            "expected_result.txt": "input_p3dbg.txt",
            "expected.txt": SCREEN,
        },
        "extra_files": "p3_parser/languages",  # copied next to the input
    },
}
# Compared only with the last line of the actual file.
LAST_LINE_ONLY = {"expected_result.txt"}


def read_lines(path):
    """Lines of a file, without spaces at the start and end. Empty lines are ignored."""
    text = path.read_bytes().decode("utf-8", errors="replace")
    lines = [line.strip() for line in text.split("\n")]
    return [line for line in lines if line]


def find_program(name):
    for path in (BUILD / name, BUILD / f"{name}.exe"):
        if path.is_file():
            return path
    return None


def run_test(practical, test):
    """Runs one test. Returns a list of problems (empty if it passes)."""
    config = PRACTICALS[practical]
    expected = [name for name in config["compare"] if (test / name).exists()]
    inputs = [name for name in config["inputs"] if (test / name).exists()]
    if not inputs:
        return [" or ".join(config["inputs"]) + " is missing"]
    if len(inputs) > 1:
        return ["there must be only one input: " + " or ".join(inputs)]
    if not expected:
        return ["there are no expected files"]
    unknown = sorted(path.name for path in test.glob("expected*") if path.name not in config["compare"])
    if unknown:
        return [f"unknown expected file: {name} ({practical} uses {', '.join(config['compare'])})"
                for name in unknown]
    program = find_program(config["program"])
    if program is None:
        return [f"program '{config['program']}' not found: build it first"]

    # Copy the test without its expected files, and run the program there.
    folder = BUILD / "tests" / practical / test.name
    shutil.rmtree(folder, ignore_errors=True)
    if "extra_files" in config and (ROOT / config["extra_files"]).is_dir():
        shutil.copytree(ROOT / config["extra_files"], folder)
    shutil.copytree(test, folder, ignore=shutil.ignore_patterns("expected*"),
                    dirs_exist_ok=True)
    args_file = folder / "args.txt"
    args = shlex.split(args_file.read_text()) if args_file.exists() else []
    try:
        # argv[0] is only the program name (e.g. "preprocessor"), not its full
        # path, so that it is the same on every computer
        result = subprocess.run(
            [config["program"], *args, inputs[0]], executable=str(program),
            cwd=folder, timeout=TIMEOUT,
            stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    except subprocess.TimeoutExpired:
        return [f"the program did not finish in {TIMEOUT} seconds"]
    (folder / SCREEN).write_bytes(result.stdout)

    problems = []
    if result.returncode < 0 or result.returncode > 255:
        problems.append(f"the program crashed (code {result.returncode})")
    for name in expected:
        actual = folder / config["compare"][name]
        if not actual.exists():
            problems.append(f"{actual.name} was not created")
            continue
        want, got = read_lines(test / name), read_lines(actual)
        if name in LAST_LINE_ONLY:
            got = got[-1:]
        if want != got:
            diff = list(difflib.unified_diff(want, got, lineterm=""))[2:]
            problems.append("\n".join(
                [f"{actual.name} differs from {name} (- expected, + actual):", *diff]))
    return problems


def main():
    # A trailing / or \ (e.g. from tab completion) is ignored
    selected = [name.rstrip("/\\") for name in sys.argv[1:]] or list(PRACTICALS)
    for practical in selected:
        if practical not in PRACTICALS:
            sys.exit(f"Unknown practical: {practical}")

    passed = failed = 0
    for practical in selected:
        print(f"== {practical} ==")
        if not any((ROOT / practical / "src").rglob("*.c")):
            print("  skipped: not started (no .c files in src/)")
            continue
        tests_folder = ROOT / practical / "tests"
        if not tests_folder.is_dir():
            print(f"  no tests: the folder {practical}/tests/ is missing")
            continue
        tests = sorted(path for path in tests_folder.iterdir() if path.is_dir())
        if not tests:
            print("  no tests")
        for test in tests:
            problems = run_test(practical, test)
            print(f"  {'FAIL' if problems else 'PASS'}  {test.name}")
            for problem in problems:
                print("        " + problem.replace("\n", "\n        "))
            if problems:
                failed += 1
            else:
                passed += 1

    print(f"\n{passed} passed, {failed} failed")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
