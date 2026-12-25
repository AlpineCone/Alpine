"""Writes the numbers and the picture that the test scene needs: scene.py <compiled shader without its ending>"""
import json, math, pathlib, struct, sys

out = sys.argv[1]
blocks = {block["name"]: block for block in json.loads(pathlib.Path(f"{out}.json").read_text())}


def unit(v):
    length = math.sqrt(sum(x * x for x in v))
    return [x / length for x in v]


def dot(a, b):
    return sum(x * y for x, y in zip(a, b))


def cross(a, b):
    return [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]]


eye, target = [6.5, 4.2, 8.5], [0, -0.3, 0]
back = unit([a - b for a, b in zip(eye, target)])
right = unit(cross([0, 1, 0], back))
up = cross(back, right)
near, far, focus = 0.1, 60, 1 / math.tan(math.radians(25))
rows = [[*(focus * x for x in right), -focus * dot(right, eye)], [*(focus * x for x in up), -focus * dot(up, eye)]]
depth = [*back, -dot(back, eye)]
rows.append([far / (near - far) * x for x in depth])
rows[2][3] += near * far / (near - far)
rows.append([-x for x in depth])
values = {
    "camera": [rows[row][column] for column in range(4) for row in range(4)],
    "eye": eye,
    "time": [2],
    "sun": unit([0.5, 0.6, -0.35]),
    "fogStart": [9],
    "sky": [0.35, 0.55, 0.85, 1],
}
for name, block in blocks.items():
    data = bytearray(block["size"])
    for field in block["fields"]:
        numbers = field["values"] or values[field["name"]]
        assert len(numbers) == field["count"], field
        letter = "i" if field["isWhole"] else "f"
        numbers = [int(x) if field["isWhole"] else x for x in numbers]
        struct.pack_into(f"<{len(numbers)}{letter}", data, field["offset"], *numbers)
    pathlib.Path(f"{out}.{'frame' if name == 'frame' else 'material'}").write_bytes(data)

# Two tracks of a ski, 64 by 64 points.
tracks = bytearray()
for y in range(64):
    for x in range(64):
        middle = 20 + 6 * math.sin(y / 64 * math.tau)
        inside = min(abs(x - middle), abs(x - middle - 9)) < 2.2
        tracks += bytes([230 if inside else 15, 0, 0, 255])
pathlib.Path(f"{out}.tracks").write_bytes(tracks)
