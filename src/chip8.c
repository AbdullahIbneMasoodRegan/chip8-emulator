#include "chip8.h"

/* TODO: the 80-byte hex font (see docs/architecture.md) */

void chip8_init(Chip8 *c)
{
    (void)c;
    /* TODO: zero the struct, copy the font to CHIP8_FONT_START, set pc */
}

bool chip8_load_rom(Chip8 *c, const char *path)
{
    (void)c;
    (void)path;
    /* TODO: open the file, check it fits in memory, read it to CHIP8_PROGRAM_START */
    return false;
}

void chip8_cycle(Chip8 *c)
{
    (void)c;
    /* TODO: fetch the 2-byte opcode, advance pc, decode X/Y/N/NN/NNN,
     * then switch on the first nibble. Start with the six opcodes the
     * IBM logo ROM uses: 00E0, 1NNN, 6XNN, 7XNN, ANNN, DXYN. */
}

void chip8_tick_timers(Chip8 *c)
{
    (void)c;
    /* TODO: decrement delay_timer and sound_timer if above zero */
}
