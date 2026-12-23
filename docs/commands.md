# Command reference

A `scrim` is a plain text file with one command per line. Tokens are separated
by any whitespace (spaces, tabs or newlines), so a command's arguments may also
be spread across several lines. Empty files are valid: they do nothing.

All colour components are integers in `0..255`. Coordinates and sizes are
integers; a `(0, 0)` origin is the top-left corner, `x` grows to the right and
`y` grows downwards.

| Command | Syntax | Description |
| --- | --- | --- |
| blank | `blank <w> <h> <r> <g> <b>` | Discards the current image and creates a new `w` x `h` image filled with the colour `(r, g, b)`. |
| open | `open <path>` | Loads a PNG file and makes it the current image. |
| save | `save <path>` | Writes the current image to a PNG file (creating parent folders if needed). |
| invert | `invert` | Inverts every channel of every pixel (`255 - value`). |
| to_gray_scale | `to_gray_scale` | Replaces each pixel by the average of its three channels. |
| replace | `replace <r1> <g1> <b1> <r2> <g2> <b2>` | Replaces every pixel equal to `(r1, g1, b1)` by `(r2, g2, b2)`. |
| fill | `fill <x> <y> <w> <h> <r> <g> <b>` | Paints the rectangle of size `w` x `h` with its top-left at `(x, y)`, clipped to the image bounds. |
| h_mirror | `h_mirror` | Mirrors the image across the vertical axis (left/right flip). |
| v_mirror | `v_mirror` | Mirrors the image across the horizontal axis (top/bottom flip). |
| move | `move <dx> <dy>` | Shifts the pixels by `(dx, dy)`; pixels pushed outside are lost and the vacated area is white. |
| slide | `slide <dx> <dy>` | Like `move`, but pixels wrap around to the opposite side. |
| crop | `crop <x> <y> <w> <h>` | Keeps only the rectangle of size `w` x `h` at `(x, y)`, clipped to the image bounds. |
| resize | `resize <x> <y> <w> <h>` | Produces a `w` x `h` image; the old image is copied so that its pixel `(x, y)` lands at `(0, 0)` (white elsewhere). |
| rotate_left | `rotate_left` | Rotates the image 90 degrees counter-clockwise. |
| rotate_right | `rotate_right` | Rotates the image 90 degrees clockwise. |
| scaleup | `scaleup <fx> <fy>` | Scales the image up by integer factors `fx` (horizontal) and `fy` (vertical). |
| add | `add <path> <r> <g> <b> <x> <y>` | Overlays another PNG at `(x, y)`, skipping every pixel whose colour equals the neutral `(r, g, b)`. |
| chain | `chain <path1> [<path2> ...] end` | Runs one or more other scrim files on the current image, in order. `blank`, `open` and `save` inside chained files are ignored so the chain keeps working on the image it received. |

## Examples

Create a gradient-less blank image and invert it:

```
blank 200 150 90 120 200
invert
save output/example.png
```

Overlay a logo on a photo and convert the result to grayscale:

```
open input/fcul.png
add input/vu.png 255 255 255 20 20
to_gray_scale
save output/result.png
```

Reuse a script as a building block. Everything except the transformation inside
the chained file is ignored (`open`, `save` and `blank`), so this just inverts
the current image:

```
open input/photo.png
chain scrims/invert1.scrim end
save output/final.png
```

## Notes

- `open` and `add` paths are resolved relative to the current working
  directory, so run the program from the project root (or pass absolute paths).
- A missing file for `add` is reported and the command is skipped; a missing
  file for `open` aborts the run with an error.
- `chain` keeps a call stack of the files being processed, so a script that
  includes itself is ignored instead of looping forever.
