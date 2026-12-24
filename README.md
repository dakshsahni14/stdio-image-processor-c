# Image Processor in C (`<stdio.h>` Only)

An array-based image processing program written in C using **only `<stdio.h>`**—no `stdlib.h`, `string.h`, `math.h`, or external image libraries.

Built as a first-year B.Tech group project for **Data Structures using C** (Department of Artificial Intelligence & Data Engineering, MNIT Jaipur).

## Sample Results

![Before and after comparison](samples/comparison.png)

## Why PPM (P3)?

Formats like PNG and JPG use compression (Deflate/LZ77/Huffman or 8×8 DCT frequency transforms) that take thousands of lines to decode from scratch. **ASCII PPM (`P3`)** stores images as plain-text RGB integers directly after a 3-line header:

```text
P3
600 338
255
87 111 129
88 112 130
...
```

This lets the program load an image straight into a 3D integer matrix (`image[row][col][channel]`) using standard `fscanf` and write it back out with `fprintf`.

## Features

1. **Load PPM (`P3`) Image** — parses header dimensions, max color value, and RGB pixels into a 3D matrix
2. **Crop** — extracts a rectangular sub-region starting from `(start_col, start_row)`
3. **Rotate 90° Clockwise** — remaps coordinates via `temp[col][height - 1 - row]` and swaps dimensions
4. **Resize** — nearest-neighbor scaling using pure integer math (`(row * height) / new_h`, `(col * width) / new_w`)
5. **Flip** — horizontal and vertical mirroring
6. **Grayscale** — integer luminance approximation: `(30*R + 59*G + 11*B) / 100`
7. **Invert Colors (Negative)** — subtracts each channel from `max_color`
8. **Save PPM (`P3`) Image** — exports the modified array back to disk

## Memory Design

Because dynamic allocation (`malloc`) requires `<stdlib.h>`, the program uses two fixed global 3D arrays (`SIDE = 1000`):

```c
int image[1000][1000][3];
int temp[1000][1000][3];
```

- Each array takes `1000 × 1000 × 3 × 4` bytes (about **11.4 MB**, or **22.9 MB** total).
- Declaring them globally places them in the **BSS segment** rather than the stack, avoiding stack overflow crashes on Windows.
- Spatial operations (crop, rotate, resize, flip) write into `temp` before copying back to `image` so source pixels aren't overwritten mid-loop; color filters modify `image` in place.

## How to Build & Run

### 1. Prepare a P3 `.ppm` input image (optional helper)

Because standard image viewers don't export ASCII P3 directly, `converter.py` uses Pillow outside C solely to convert PNG/JPG inputs into P3 `.ppm` (resized with `thumbnail()` to stay within `SIDE = 1000`):

```bash
pip install pillow
python convert.py
```

This creates `input.ppm` from `image.png`. To inspect the processed output as a PNG afterward:

```python
from PIL import Image
Image.open("output.ppm").save("final.png")
```

*(Alternatively, install the PBM/PPM/PGM Viewer extension in VS Code to open `.ppm` files directly.)*

### 2. Compile & run the C program

```bash
gcc image_processor.c -o image_processor
./image_processor
```

On Windows PowerShell:

```powershell
gcc image_processor.c -o image_processor.exe
.\image_processor.exe
```

### 3. Input assumptions

The loader expects a clean, comment-free ASCII PPM (`P3`) file formatted like the header above (matching the output of `convert.py`).

## Team

B.Tech (Artificial Intelligence & Data Engineering), MNIT Jaipur

| Roll No. | Name | Contribution |
| :--- | :--- | :--- |
| `2026UAI1211` | **Daksh Sahni** | `skip_comments()`, `load_image()` (file handling), `save_image()` |
| `2026UAI1218` | **Deepak Singh Rathore** | `crop_image()`, `resize_image()`, `rotate_90_clockwise()` |
| `2026UAI1786` | **Shreya Verma** | `invert_image()`, `main()` |
| `2026UAI1305` | **Harsh Kumar** | `invert_colors()`, `apply_grayscale()`, Presentation |
