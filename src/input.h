#ifndef INPUT_H
#define INPUT_H

#include <stdbool.h>
#include "chip8.h"

/* Process pending SDL events and update c->keys.
 * Returns false when the user asks to quit. */
bool input_poll(Chip8 *c);

#endif /* INPUT_H */
