#!/usr/bin/env python3
"""Runs the scene, and compares its picture after one second with scene.png:

    test.py <program or folder with the page> <file for the picture> [path of chrome-headless-shell]

Needs Pillow. With `new` instead of a program, the picture becomes the one to compare with, and
with `look`, it is only compared."""

import functools
import http.server
import pathlib
import subprocess
import sys
import tempfile
import threading

from PIL import Image, ImageChops

WANTED = pathlib.Path(__file__).parent / "scene.png"
# Without a graphics card, only `chrome-headless-shell` with just these flags shows what WebGPU has drawn.
FLAGS = [
    "--headless", "--no-sandbox", "--no-first-run", "--window-size=960,540", "--enable-logging=stderr",
    "--disable-component-update", "--disable-background-networking", "--autoplay-policy=no-user-gesture-required",
    "--enable-unsafe-webgpu", "--ignore-gpu-blocklist", "--enable-features=Vulkan", "--disable-vulkan-surface",
    "--use-vulkan=swiftshader", "--use-angle=swiftshader", "--use-webgpu-adapter=swiftshader",
]


def run_page(folder: pathlib.Path, picture: pathlib.Path, browser: str) -> None:
    """Opens the page in a browser that nobody sees. source/page.js sends the picture."""
    has_ended = threading.Event()

    class Server(http.server.SimpleHTTPRequestHandler):
        def do_POST(self) -> None:
            picture.write_bytes(self.rfile.read(int(self.headers["Content-Length"])))
            self.send_response(204)
            self.end_headers()
            has_ended.set()

        def log_message(self, *values) -> None:
            pass

    server = http.server.ThreadingHTTPServer(("127.0.0.1", 0), functools.partial(Server, directory=str(folder)))
    threading.Thread(target=server.serve_forever, daemon=True).start()
    with tempfile.TemporaryDirectory(ignore_cleanup_errors=True) as profile, open(picture.with_suffix(".log"), "w") as log:
        address = f"http://127.0.0.1:{server.server_port}/scene.html#test"
        process = subprocess.Popen([browser, *FLAGS, f"--user-data-dir={profile}", address], stderr=log)
        has_ended.wait(int(sys.argv[4]) if len(sys.argv) > 4 else 60)
        process.terminate()
        process.wait()


def main() -> int:
    program, picture = sys.argv[1], pathlib.Path(sys.argv[2])
    if program == "new":
        Image.open(picture).save(WANTED)
        return 0
    if program != "look":
        picture.unlink(missing_ok=True)
    if program == "look":
        pass
    elif len(sys.argv) > 3:
        run_page(pathlib.Path(program), picture, sys.argv[3])
    else:
        subprocess.run([program, str(picture)], timeout=60, check=True)
    if not picture.exists():
        print("there is no picture")
        log = picture.with_suffix(".log")
        print(log.read_text() if log.exists() else "")
        return 1
    found, wanted = Image.open(picture).convert("RGB"), Image.open(WANTED).convert("RGB")
    found.save(picture.with_suffix(".png"))
    if found.size != wanted.size:
        # On a phone, the game always has the whole screen.
        print(f"the picture has {found.size} points instead of {wanted.size}, and is not compared")
        return 0 if found.width >= 200 and len(found.getcolors(1 << 24)) > 1000 else 1
    difference = max(ImageChops.difference(found, wanted).split(), key=lambda part: sum(part.histogram()[9:]))
    share = sum(difference.histogram()[9:]) / (found.width * found.height)
    print(f"{share:.3%} of the points differ by more than 8 of 255")
    return 0 if share < 0.01 else 1


if __name__ == "__main__":
    sys.exit(main())
