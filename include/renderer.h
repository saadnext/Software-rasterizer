/**
 * renderer.h
 * Author: Saad (github.com/saadnext)
 *
 * A tiny software rasterizer that draws primitives (rectangles, circles,
 * circle outlines and lines) directly into an RGB pixel buffer, with
 * optional analytic anti-aliasing. No GPU, no external graphics library -
 * everything is plain C + math.h.
 *
 * The buffer is exported as a binary PPM (P6) file, which most image
 * viewers (feh, GIMP, etc.) can open directly.
 */

#ifndef RENDERER_H
#define RENDERER_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

/* ------------------------------------------------------------------- */
/*  Canvas configuration                                                */
/* ------------------------------------------------------------------- */

#define CANVAS_WIDTH  800
#define CANVAS_HEIGHT 800
#define CANVAS_PIXEL_COUNT (CANVAS_WIDTH * CANVAS_HEIGHT)

/** Maps a (row, col) pixel coordinate to a flat buffer index. */
#define PIXEL_INDEX(row, col) ((row) * (CANVAS_WIDTH) + (col))

/* ------------------------------------------------------------------- */
/*  Types                                                               */
/* ------------------------------------------------------------------- */

typedef struct {
    float x, y;
} Vector2;

/**
 * Global toggle for anti-aliasing. When disabled, every primitive falls
 * back to a hard-edged rasterization path. Declared here so demo code can
 * flip it between draw calls (see examples/demo.c).
 */
extern bool anti_aliasing_enabled;

/* ------------------------------------------------------------------- */
/*  Canvas lifecycle                                                    */
/* ------------------------------------------------------------------- */

/** Allocates a zero-initialized RGB pixel buffer of `width * height` pixels. */
uint32_t *canvas_create(int width, int height);

/** Fills every pixel in the buffer with a single 0xRRGGBB color. */
void canvas_clear(uint32_t *pixels, uint32_t color);

/** Writes the buffer out as a binary PPM (P6) image. */
void canvas_save_ppm(const uint32_t *pixels, const char *file_path);

/**
 * Writes the buffer out as a PNG image (via stb_image_write). Returns
 * true on success, false if the file could not be written.
 */
bool canvas_save_png(const uint32_t *pixels, const char *file_path);

/** Opens the given image with the system's default viewer (uses `feh`). */
void canvas_display(const char *file_path);

/* ------------------------------------------------------------------- */
/*  Primitives                                                          */
/* ------------------------------------------------------------------- */

void draw_rect(uint32_t *pixels, Vector2 position, Vector2 size, uint32_t color);

void draw_circle(uint32_t *pixels, Vector2 center, float radius, uint32_t color);

void draw_circle_outline(uint32_t *pixels, Vector2 center, float radius,
                          float thickness, uint32_t color);

/** Anti-aliased line using a coverage-based (analytic) technique. */
void draw_line(uint32_t *pixels, Vector2 start, Vector2 end, uint32_t color);

/** Alternative anti-aliased line using Xiaolin Wu's algorithm. */
void draw_line_wu(uint32_t *pixels, float x0, float y0, float x1, float y1,
                   uint32_t color);

/* ------------------------------------------------------------------- */
/*  Compositing helpers                                                 */
/* ------------------------------------------------------------------- */

/**
 * Alpha-blends `color` over `bg` in linear space (gamma-correct), weighted
 * by `coverage` in [0, 1]. Used internally by every AA-capable primitive.
 */
uint32_t blend_gamma_correct(uint32_t color, uint32_t bg, float coverage);

#endif /* RENDERER_H */
