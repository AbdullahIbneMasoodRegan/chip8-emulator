#include "display.h"

bool display_init(Display *d, int scale)
{
    (void)d;
    (void)scale;
    /* TODO: SDL_CreateWindow and SDL_CreateRenderer */
    return false;
}

void display_draw(Display *d, const Chip8 *c)
{
    (void)d;
    (void)c;
    /* TODO: clear, draw one filled rect per lit pixel, present */
}

void display_destroy(Display *d)
{
    (void)d;
    /* TODO: destroy the renderer and window */
}
