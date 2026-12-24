from PIL import Image

img = Image.open("image.png").convert("RGB")
img.thumbnail((1000, 1000))
w, h = img.size

with open("input.ppm", "w") as f:
    f.write(f"P3\n{w} {h}\n255\n")
    for r, g, b in img.get_flattened_data():
        f.write(f"{r} {g} {b}\n")