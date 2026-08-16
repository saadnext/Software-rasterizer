/**
 * demo.c
 * Author: Saad (github.com/saadnext)
 *
 * A "sunburst" composition that exercises every primitive in the
 * rasterizer at once: filled rects, filled circles, circle outlines, and
 * anti-aliased lines — arranged with a single cohesive palette instead of
 * a random grab-bag of shapes.
 *
 * Build and run via `make run` from the project root.
 */

#include "renderer.h"
#include <stdlib.h>
#include <math.h>

#ifndef PI
#define PI 3.14159265358979323846f
#endif

/* --- Palette ------------------------------------------------------- */
#define COLOR_BACKGROUND 0x0d1b2au /* deep navy            */
#define COLOR_SUN_CORE   0xffb703u /* warm gold            */
#define COLOR_SUN_EDGE   0xfb8500u /* burnt orange         */
#define COLOR_RING_OUTER 0x219ebcu /* muted teal           */
#define COLOR_RING_INNER 0x8ecae6u /* pale sky blue        */
#define COLOR_ACCENT_A   0xef476fu /* coral pink           */
#define COLOR_ACCENT_B   0x06d6a0u /* mint green           */
#define COLOR_FRAME      0xffb703u /* gold, matches sun    */

static void draw_ray_burst(uint32_t *canvas, Vector2 center, float inner_r,
                            float outer_r, int count)
{
    for (int i = 0; i < count; ++i) {
        float angle = (2.0f * PI * (float)i) / (float)count;
        float c = cosf(angle);
        float s = sinf(angle);

        Vector2 start = {center.x + inner_r * c, center.y + inner_r * s};
        Vector2 end = {center.x + outer_r * c, center.y + outer_r * s};

        /* Alternate two warm tones so the burst reads as textured rather
         * than flat, and shorten every 3rd ray for a less rigid silhouette. */
        uint32_t color = (i % 2 == 0) ? COLOR_SUN_EDGE : COLOR_SUN_CORE;
        if (i % 3 == 0) {
            end.x = center.x + (outer_r * 0.82f) * c;
            end.y = center.y + (outer_r * 0.82f) * s;
        }

        draw_line(canvas, start, end, color);
    }
}

static void draw_orbit_dots(uint32_t *canvas, Vector2 center, float radius,
                             const float angles_deg[], const uint32_t colors[],
                             int count)
{
    for (int i = 0; i < count; ++i) {
        float angle = angles_deg[i] * (PI / 180.0f);
        Vector2 pos = {
            center.x + radius * cosf(angle),
            center.y + radius * sinf(angle),
        };
        draw_circle(canvas, pos, 14, colors[i]);
        draw_circle_outline(canvas, pos, 14, 2, COLOR_BACKGROUND);
    }
}

/** Draws a simple L-shaped bracket in one of the four canvas corners. */
static void draw_corner_bracket(uint32_t *canvas, Vector2 corner, float dir_x,
                                 float dir_y, float length, float thickness,
                                 uint32_t color)
{
    Vector2 h_size = {length, thickness};
    Vector2 v_size = {thickness, length};

    Vector2 h_pos = {
        (dir_x > 0) ? corner.x : corner.x - length,
        (dir_y > 0) ? corner.y : corner.y - thickness,
    };
    Vector2 v_pos = {
        (dir_x > 0) ? corner.x : corner.x - thickness,
        (dir_y > 0) ? corner.y : corner.y - length,
    };

    draw_rect(canvas, h_pos, h_size, color);
    draw_rect(canvas, v_pos, v_size, color);
}

int main(void)
{
    const char *output_path = "test_shapes.ppm";
    Vector2 center = {CANVAS_WIDTH / 2.0f, CANVAS_HEIGHT / 2.0f};

    uint32_t *canvas = canvas_create(CANVAS_WIDTH, CANVAS_HEIGHT);
    canvas_clear(canvas, COLOR_BACKGROUND);

    /* Frame the composition with corner brackets, poster-style. */
    float margin = 30, bracket_len = 70, bracket_thickness = 6;
    draw_corner_bracket(canvas, (Vector2){margin, margin}, 1, 1,
                         bracket_len, bracket_thickness, COLOR_FRAME);
    draw_corner_bracket(canvas, (Vector2){CANVAS_WIDTH - margin, margin}, -1, 1,
                         bracket_len, bracket_thickness, COLOR_FRAME);
    draw_corner_bracket(canvas, (Vector2){margin, CANVAS_HEIGHT - margin}, 1, -1,
                         bracket_len, bracket_thickness, COLOR_FRAME);
    draw_corner_bracket(canvas, (Vector2){CANVAS_WIDTH - margin, CANVAS_HEIGHT - margin},
                         -1, -1, bracket_len, bracket_thickness, COLOR_FRAME);

    /* Faint outer orbit rings, largest to smallest so overlaps blend cleanly. */
    draw_circle_outline(canvas, center, 260, 1.5f, COLOR_RING_INNER);
    draw_circle_outline(canvas, center, 205, 2, COLOR_RING_OUTER);

    /* Sunburst rays sit between the rings and the sun's core. */
    draw_ray_burst(canvas, center, 95, 190, 48);

    /* A few "planets" riding the outer ring at hand-picked angles. */
    float orbit_angles[] = {35, 110, 172, 233, 305};
    uint32_t orbit_colors[] = {
        COLOR_ACCENT_A, COLOR_ACCENT_B, COLOR_RING_INNER, COLOR_ACCENT_A, COLOR_ACCENT_B,
    };
    draw_orbit_dots(canvas, center, 205, orbit_angles, orbit_colors, 5);

    /* The sun itself: warm core with a crisp contrasting rim. */
    draw_circle(canvas, center, 85, COLOR_SUN_CORE);
    draw_circle_outline(canvas, center, 85, 3, COLOR_SUN_EDGE);
    draw_circle_outline(canvas, center, 55, 2, COLOR_BACKGROUND);

    canvas_save_ppm(canvas, output_path);
    free(canvas);
    canvas_display(output_path);

    return 0;
}
