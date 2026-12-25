#!/usr/bin/env python3
"""Makes an app out of the library that `tempra build --target arm64-android` has built:

    android.py game.apk --id com.example.game --title Game libgame.so [x64/libgame.so]

Needs the SDK of Android in ANDROID_HOME and Java. The app is signed for trying it, and not for a
store. The editor will do this by itself later."""

import argparse
import os
import pathlib
import struct
import subprocess
import tempfile
import zipfile

ROOT = pathlib.Path(__file__).resolve().parent.parent
FOLDERS = {183: "arm64-v8a", 62: "x86_64"}  # The numbers that say in a library which processor it is for.
OLDEST, NEWEST = 29, 35


def newest(folder: pathlib.Path) -> pathlib.Path:
    """The folder of the newest version, such as 36.0.0. Those with other names are previews."""
    versions = [each for each in folder.iterdir() if each.name.removeprefix("android-").replace(".", "").isdigit()]
    return max(versions, key=lambda each: [int(part) for part in each.name.removeprefix("android-").split(".")])


def run(*command: object) -> None:
    subprocess.run([str(part) for part in command], check=True)


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("app", type=pathlib.Path)
    parser.add_argument("libraries", type=pathlib.Path, nargs="+", help="one for each processor, with the same name")
    parser.add_argument("--id", required=True, help="the name that no other app has, such as com.example.game")
    parser.add_argument("--title", required=True)
    parser.add_argument("--version", default="1.0")
    parser.add_argument("--sdl", type=pathlib.Path, default=ROOT / "libraries" / "sdl")
    options = parser.parse_args()
    sdk = pathlib.Path(os.environ["ANDROID_HOME"])
    tools, system = newest(sdk / "build-tools"), newest(sdk / "platforms") / "android.jar"

    with tempfile.TemporaryDirectory() as name:
        folder = pathlib.Path(name)
        text = (ROOT / "android" / "AndroidManifest.xml").read_text()
        values = {
            "id": options.id,
            "title": options.title,
            "version": options.version,
            "library": options.libraries[0].stem.removeprefix("lib"),
        }
        for key, value in values.items():
            text = text.replace(f"@{key}@", value.replace("&", "&amp;").replace('"', "&quot;").replace("<", "&lt;"))
        (folder / "AndroidManifest.xml").write_text(text)

        sources = [*(options.sdl / "android").rglob("*.java"), *(ROOT / "android").rglob("*.java")]
        run("javac", "-nowarn", "-source", "8", "-target", "8", "-encoding", "utf-8", "-classpath", system, "-d", folder / "classes", *sources)
        run(tools / "d8", "--release", "--min-api", OLDEST, "--lib", system, "--output", folder, *(folder / "classes").rglob("*.class"))
        run(
            tools / "aapt2", "link", "-I", system, "--manifest", folder / "AndroidManifest.xml", "--min-sdk-version", OLDEST,
            "--target-sdk-version", NEWEST, "--debug-mode", "-o", folder / "raw.apk")
        with zipfile.ZipFile(folder / "raw.apk", "a", zipfile.ZIP_DEFLATED) as package:
            package.write(folder / "classes.dex", "classes.dex")
            for library in options.libraries:
                processor = struct.unpack_from("<H", library.read_bytes(), 18)[0]
                package.write(library, f"lib/{FOLDERS[processor]}/{library.name}")
        run(tools / "zipalign", "-f", "4", folder / "raw.apk", folder / "aligned.apk")
        run(
            "keytool", "-genkeypair", "-keystore", folder / "key", "-storepass", "android", "-alias", "test", "-keyalg", "RSA",
            "-validity", "10000", "-dname", "CN=Test")
        run(tools / "apksigner", "sign", "--ks", folder / "key", "--ks-pass", "pass:android", "--out", options.app, folder / "aligned.apk")


if __name__ == "__main__":
    main()
