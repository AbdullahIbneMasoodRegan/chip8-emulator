#ifndef DISPLAY_H
#define DISPLAY_H

#include <stdbool.h>
#include <SDL.h>
#include "chip8.h"

typedef struct {
    SDL_Window   *window;
    SDL_Renderer *renderer;
    int           scale;
} Display;

/* Create a window of CHIP8_WIDTH x CHIP8_HEIGHT pixels times scale. */
bool display_init(Display *d, int scale);

/* Draw the CHIP-8 frame buffer. */
void display_draw(Display *d, const Chip8 *c);

void display_destroy(Display *d);

#endif /* DISPLAY_H */
