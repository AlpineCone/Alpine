"""Runs all tests of the scripts: test.py <tempra> [batches] [flags for the build]

Every batch has 40 random scripts. Each one runs as bytecode and as native code with 5 different
rows of events, and has to print and change the same."""

import pathlib
import shutil
import subprocess
import sys
import tempfile

HERE = pathlib.Path(__file__).parent
SOURCE = HERE / "source"
TEMPRA = sys.argv[1]
BATCHES = int(sys.argv[2]) if len(sys.argv) > 2 else 3
FLAGS = sys.argv[3:]


def run(*command, folder=SOURCE):
    result = subprocess.run([str(each) for each in command], cwd=folder, capture_output=True, text=True, timeout=300)
    if result.returncode != 0:
        print(result.stdout[-3000:], result.stderr[-3000:])
        sys.exit(f"failed: {' '.join(str(each) for each in command)}")
    return result.stdout


def main():
    for test in ["test.tempra", "run_test.tempra"]:
        print(test, run(TEMPRA, "test", test).strip())
    with tempfile.TemporaryDirectory() as name:
        folder = pathlib.Path(name)
        for each in SOURCE.glob("*.tempra"):
            shutil.copy(each, folder)
        run(TEMPRA, "build", "-o", folder / "export", "export.tempra", folder=folder)
        run(TEMPRA, "build", "-o", folder / "same", "same.tempra", folder=folder)
        scripts = [(HERE / "samples" / "run.ridge").read_text()]
        scripts += [run(sys.executable, HERE / "generate.py", seed, 40) for seed in range(1, BATCHES + 1)]
        for number, text in enumerate(scripts):
            script = folder / "random.ridge"
            script.write_text(text)
            print("nodes:", run(folder / "same", script).strip())
            run(folder / "export", script, folder / "made.tempra")
            run(TEMPRA, "build", *FLAGS, "-o", folder / "compare", "compare.tempra", folder=folder)
            print(f"batch {number}:", run(folder / "compare", script, 5).strip())


main()
