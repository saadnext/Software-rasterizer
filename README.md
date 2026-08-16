# Software Rasterizer

A tiny 2D software rasterizer written in plain C — no graphics API, no
GPU. Every pixel is computed and blended by hand into an RGB buffer,
which is then exported as a real PNG file via
[stb_image_write](https://github.com/nothings/stb) (a raw PPM export is
also available).

Built as a from-first-principles exercise in rasterization and
anti-aliasing: rectangles, filled circles, circle outlines, and lines are
all drawn using analytic coverage tests rather than simple boolean
in/out checks, so edges come out smooth instead of jagged.

![demo](docs/demo.png)

## Features

- **Rectangles** — anti-aliased via exact pixel/rectangle overlap area.
- **Filled circles & rings** — anti-aliased via signed distance to the
  edge.
- **Lines** — two independent implementations:
  - a coverage-splitting rasterizer (`draw_line`)
  - a classic Xiaolin Wu line (`draw_line_wu`), kept as a reference
    implementation.
- **Gamma-correct alpha blending** — every blend happens in linear light
  and is re-encoded to sRGB, avoiding the "muddy" look of naive alpha
  compositing.
- **PNG export** — via the single-header
  [stb_image_write](https://github.com/nothings/stb) library (vendored
  in `include/`), so output is a real, portable `.png` — no extra
  dependencies to install. Raw PPM export (`canvas_save_ppm`) is also
  available if you'd rather post-process with something else.
- Anti-aliasing can be toggled globally at runtime via
  `anti_aliasing_enabled`.

## Project layout

```
software-rasterizer/
├── include/
│   ├── renderer.h            # Public API (types + function declarations)
│   └── stb_image_write.h      # Vendored single-header PNG/BMP/etc. writer
├── src/
│   └── renderer.c              # Primitive implementations
├── examples/
│   └── demo.c                    # Sample scene exercising every primitive
├── docs/
│   └── demo.png                    # README preview image
├── Makefile
└── README.md
```

## Building & running

Requires a C compiler and `libm`. No external image library needed —
PNG writing is handled by the vendored `stb_image_write.h`.

**Linux / macOS:**

```bash
make        # builds bin/demo
make run    # builds and runs, writing + opening test_shapes.png
make clean
```

Image display shells out to a platform default (`open` on macOS, `feh` on
Linux — install it with e.g. `sudo apt install feh`, or edit
`canvas_display()` in `src/renderer.c` to use your viewer of choice).

**Windows:**

The `Makefile` needs a Unix-like `make`; the simplest setup is
[w64devkit](https://github.com/raysan5/raylib/releases) (bundles GCC +
`make`) or [MSYS2](https://www.msys2.org/) (`pacman -S mingw-w64-x86_64-gcc make`).
From that shell:

```bash
make
make run
```

`canvas_display()` opens the image via `cmd /c start`, which hands the
`.png` file to whatever's registered as its default viewer — which on
Windows is almost always Photos or a browser out of the box, so no extra
viewer install is needed (unlike the old PPM-only version).

## Using it in your own code

```c
#include "renderer.h"

uint32_t *canvas = canvas_create(CANVAS_WIDTH, CANVAS_HEIGHT);
canvas_clear(canvas, 0x000000);

draw_circle(canvas, (Vector2){400, 400}, 100, 0x00aaff);
draw_rect(canvas, (Vector2){10, 10}, (Vector2){50, 20}, 0xff0000);

canvas_save_png(canvas, "output.png");
free(canvas);
```

## Notes

- Colors are packed as `0xRRGGBB`.
- The canvas size is currently fixed at compile time
  (`CANVAS_WIDTH` / `CANVAS_HEIGHT` in `renderer.h`); making it
  runtime-configurable would just mean threading a `width`/`height`
  pair through the API instead of the `PIXEL_INDEX` macro.
- `include/stb_image_write.h` is a third-party, public-domain
  single-header library ([nothings/stb](https://github.com/nothings/stb))
  vendored directly into this repo — it's not code written for this
  project, just the PNG encoder it depends on.

## Author

Saad — [github.com/saadnext](https://github.com/saadnext)

## License

MIT — see [LICENSE](LICENSE).
