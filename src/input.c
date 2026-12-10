#include <SDL.h>
#include "input.h"

/* Keypad layout:   Keyboard:
 *   1 2 3 C          1 2 3 4
 *   4 5 6 D          Q W E R
 *   7 8 9 E          A S D F
 *   A 0 B F          Z X C V
 */

bool input_poll(Chip8 *c)
{
    (void)c;
    /* TODO: SDL_PollEvent loop; map key down/up to c->keys; Esc or window close quits */
    return true;
}
