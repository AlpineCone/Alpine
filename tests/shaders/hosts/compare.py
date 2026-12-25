"""Compares two drawings of the same scene: compare.py <one> <other>. Files that end with .rgba
are also written as PNG. Fails if more than one point in a hundred is visibly different."""
import sys

from PIL import Image, ImageChops

SIZE = 512
pictures = []
for path in sys.argv[1:3]:
    if path.endswith(".rgba"):
        with open(path, "rb") as file:
            pictures.append(Image.frombytes("RGBA", (SIZE, SIZE), file.read()).convert("RGB"))
        pictures[-1].save(path.replace(".rgba", ".png"))
    else:
        pictures.append(Image.open(path).convert("RGB"))
points = ImageChops.difference(*pictures).tobytes()
steps = [max(points[i : i + 3]) for i in range(0, len(points), 3)]
different = sum(step > 8 for step in steps) / len(steps)
print(f"the same: {steps.count(0) / len(steps):.2%}, at most one step of 255 apart: "
      f"{sum(step <= 1 for step in steps) / len(steps):.2%}, more than 8 steps: {different:.2%}")
sys.exit(1 if different > 0.01 else 0)
