# Software Rasterizer

A tiny 2D software rasterizer written in plain C — no graphics API, no
GPU. Every pixel is computed and blended by hand into an RGB buffer, which
is then dumped to a `.ppm` image.

Built as a from-first-principles exercise in rasterization and
anti-aliasing: rectangles, filled circles, circle outlines, and lines are
all drawn using analytic coverage tests rather than simple boolean
in/out checks, so edges come out smooth instead of jagged.

> Add a screenshot of `test_shapes.ppm` (exported as PNG) to `docs/` and
> reference it here, e.g. `![demo](docs/demo.png)`.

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
- Anti-aliasing can be toggled globally at runtime via
  `anti_aliasing_enabled`.

## Project layout

```
software-rasterizer/
├── include/
│   └── renderer.h      # Public API (types + function declarations)
├── src/
│   └── renderer.c       # Primitive implementations
├── examples/
│   └── demo.c            # Sample scene exercising every primitive
├── Makefile
└── README.md
```

## Building & running

Requires a C compiler and `libm`.

**Linux / macOS:**

```bash
make        # builds bin/demo
make run    # builds and runs, writing + opening test_shapes.ppm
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
`.ppm` file to whatever's registered as its default viewer. **Windows
doesn't ship with native `.ppm` support** — install
[IrfanView](https://www.irfanview.com/) or [GIMP](https://www.gimp.org/)
(both read `.ppm` out of the box) so there's something to open it with,
or just open the generated `test_shapes.ppm` manually.

```bash
make        # builds bin/demo
make run    # builds and runs, writing + opening test_shapes.ppm
make clean
```

## Using it in your own code

```c
#include "renderer.h"

uint32_t *canvas = canvas_create(CANVAS_WIDTH, CANVAS_HEIGHT);
canvas_clear(canvas, 0x000000);

draw_circle(canvas, (Vector2){400, 400}, 100, 0x00aaff);
draw_rect(canvas, (Vector2){10, 10}, (Vector2){50, 20}, 0xff0000);

canvas_save_ppm(canvas, "output.ppm");
free(canvas);
```

## Notes

- Colors are packed as `0xRRGGBB`.
- The canvas size is currently fixed at compile time
  (`CANVAS_WIDTH` / `CANVAS_HEIGHT` in `renderer.h`); making it
  runtime-configurable would just mean threading a `width`/`height`
  pair through the API instead of the `PIXEL_INDEX` macro.

## Author

Saad — [github.com/saadnext](https://github.com/saadnext)

## License

MIT — see [LICENSE](LICENSE).
