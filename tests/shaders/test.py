#!/usr/bin/env python3
"""Compiles the samples, draws them with WebGPU and Vulkan, and compares: test.py <path of tempra>

Needs Playwright with Chromium, the Vulkan loader with any driver, and spirv-val. The Metal
output is drawn by the workflow on GitHub, because that needs a Mac."""
import pathlib
import shutil
import subprocess
import sys
import tempfile

ROOT = pathlib.Path(__file__).resolve().parent
ENGINE = ROOT.parent.parent
SCENE = ENGINE / "tests" / "scene" / "source"
SAMPLES = {"snow": SCENE / "snow.ridge", "everything": ROOT / "samples" / "everything.ridge"}
OUT = ROOT / "out"
BODY = "material Wrong {{ Color tint = \"#FFFFFF\"; Texture tracks; {} Surface surface(Point point) {{ {} return Surface {{ color = tint }}; }} }}"
MISTAKES = {
    ("", "val x = 1; x = 2;"): "'x' cannot change; write 'var' where it begins",
    ("", "val x = tint + point.uv;"): "a Color and a Vector2 do not go together",
    ("", "val x = point.uv.z;"): "there is no 'z' here",
    ("", "int x = 1.5;"): "expected an int, found a float",
    ("", "val x = missing;"): "there is no 'missing' here",
    ("", "if (1) { }"): "expected a bool, found an int",
    ("", "val x = 1 < 2 < 3;"): "comparisons cannot follow each other",
    ("", "break;"): "this is only possible in a loop",
    ("float again(float x) { return again(x); }", "val x = again(1);"): "'again' calls itself",
    ("float none(float x) { if (x > 1) { return 1; } }", "val x = none(1);"): "'none' can end without a result",
    ("", "tint = \"#000000\";"): "this cannot be changed",
    ("", "val x = tracks;"): "'tracks' is not a value of its own",
    ("", "val x = Surface { roughness = 1 };"): "'color' needs a value",
    ("", "val x = sin(tint, 1);"): "'sin' takes 1 values, and 2 are given",
}


def run(*command, **options):
    return subprocess.run([str(part) for part in command], cwd=ROOT / "samples", check=True, **options)


def main():
    tempra = sys.argv[1]
    OUT.mkdir(exist_ok=True)
    (ROOT / "compiled").mkdir(exist_ok=True)
    shade = OUT / "shade"
    run(tempra, "build", "-O2", "-o", shade, ENGINE / "source" / "shade.tempra")
    run(tempra, "build", "--dynamic", "-o", OUT / "vulkan", ROOT / "hosts" / "vulkan.tempra", "-lvulkan")
    problems = 0
    with tempfile.TemporaryDirectory() as folder:
        path = pathlib.Path(folder, "wrong.ridge")
        for (functions, steps), wanted in MISTAKES.items():
            path.write_text(BODY.format(functions, steps))
            command = [shade, SCENE / "forward.ridge", path, folder + "/out"]
            found = subprocess.run(command, cwd=ROOT / "samples", capture_output=True, text=True)
            if found.returncode != 1 or wanted not in found.stderr:
                problems += 1
                print(f"{functions}{steps}\n    expected: {wanted}\n    found: {found.stderr.strip()}")
    for name, sample in SAMPLES.items():
        run(shade, SCENE / "forward.ridge", sample, OUT / name)
        run("spirv-val", "--target-env", "vulkan1.1", OUT / f"{name}.spv")
        run(sys.executable, "scene.py", OUT / name)
        run("node", ROOT / "hosts" / "web.js", OUT / name, OUT / f"{name}-web.rgba")
        run(OUT / "vulkan", OUT / name, OUT / f"{name}-vulkan.rgba")
        problems += subprocess.run(
            [sys.executable, ROOT / "hosts" / "compare.py", OUT / f"{name}-web.rgba", OUT / f"{name}-vulkan.rgba"]).returncode
        # What the Mac needs, and the picture that it should draw.
        for ending in [".metal", ".frame", ".material", ".tracks", "-web.png"]:
            shutil.copy(OUT / f"{name}{ending}", ROOT / "compiled")
    print(f"{problems} problems")
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
