/**
 * demo.c
 * Author: Saad (github.com/saadnext)
 *
 * Exercises every primitive in the rasterizer and writes the result to
 * test_shapes.ppm. Build and run via `make run` from the project root.
 */

#include "renderer.h"
#include <stdlib.h>

int main(void)
{
    const char *output_path = "test_shapes.ppm";
    const uint32_t background_color = 0x000000;

    uint32_t *canvas = canvas_create(CANVAS_WIDTH, CANVAS_HEIGHT);
    canvas_clear(canvas, background_color);

    /* Corner rectangles */
    draw_rect(canvas, (Vector2){0, 0}, (Vector2){40, 80}, 0xde70ee);
    draw_rect(canvas, (Vector2){CANVAS_WIDTH - 80, CANVAS_HEIGHT - 40},
              (Vector2){80, 40}, 0xde70ee);

    /* Filled circles + outlines */
    draw_circle(canvas, (Vector2){CANVAS_WIDTH / 2, CANVAS_HEIGHT / 2}, 100, 0x0000ff);
    draw_circle_outline(canvas, (Vector2){CANVAS_WIDTH / 2, CANVAS_HEIGHT / 2}, 50, 4, 0x00fb33);
    draw_circle(canvas, (Vector2){CANVAS_WIDTH / 2 - 210, CANVAS_HEIGHT / 2}, 100, 0x0000ff);
    draw_circle_outline(canvas, (Vector2){CANVAS_WIDTH / 2, CANVAS_HEIGHT / 2}, 100, 4, 0xa0bb34);

    /* Star of lines radiating from the center */
    draw_line(canvas, (Vector2){CANVAS_WIDTH / 2, CANVAS_HEIGHT / 2},
              (Vector2){3 * CANVAS_WIDTH / 4, CANVAS_HEIGHT / 4}, 0xffffff);
    draw_line(canvas, (Vector2){CANVAS_WIDTH / 2, CANVAS_HEIGHT / 2},
              (Vector2){CANVAS_WIDTH / 2, CANVAS_HEIGHT / 4}, 0xffffff);
    draw_line(canvas, (Vector2){CANVAS_WIDTH / 4, CANVAS_HEIGHT / 2},
              (Vector2){3 * CANVAS_WIDTH / 4, CANVAS_HEIGHT / 2}, 0x4ebacd);
    draw_line(canvas, (Vector2){CANVAS_WIDTH / 2, CANVAS_HEIGHT / 2},
              (Vector2){CANVAS_WIDTH / 4, CANVAS_HEIGHT / 4}, 0xffffff);
    draw_line(canvas, (Vector2){CANVAS_WIDTH / 2, CANVAS_HEIGHT / 2},
              (Vector2){3 * CANVAS_WIDTH / 4, CANVAS_HEIGHT / 2}, 0xff0000);
    draw_line(canvas, (Vector2){CANVAS_WIDTH / 2, CANVAS_HEIGHT / 2},
              (Vector2){CANVAS_WIDTH / 2 - 40, CANVAS_HEIGHT / 4}, 0xfa0be7);
    draw_line(canvas, (Vector2){CANVAS_WIDTH / 2, CANVAS_HEIGHT / 2},
              (Vector2){CANVAS_WIDTH / 2 + 40, CANVAS_HEIGHT / 4}, 0xfa0be7);
    draw_line(canvas, (Vector2){CANVAS_WIDTH / 2, CANVAS_HEIGHT / 2},
              (Vector2){CANVAS_WIDTH / 2 - 40, 3 * CANVAS_HEIGHT / 4}, 0xaa0bef);
    draw_line(canvas, (Vector2){CANVAS_WIDTH / 2, CANVAS_HEIGHT / 2},
              (Vector2){CANVAS_WIDTH / 2 + 40, 3 * CANVAS_HEIGHT / 4}, 0xaa0bef);

    /* Full-canvas diagonals */
    draw_line(canvas, (Vector2){0, 0}, (Vector2){CANVAS_WIDTH, CANVAS_HEIGHT}, 0x00ff00);
    draw_line(canvas, (Vector2){0, CANVAS_HEIGHT}, (Vector2){CANVAS_WIDTH, 0}, 0x00ff00);

    canvas_save_ppm(canvas, output_path);
    free(canvas);
    canvas_display(output_path);

    return 0;
}
