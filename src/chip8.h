#ifndef CHIP8_H
#define CHIP8_H

#include <stdbool.h>
#include <stdint.h>

#define CHIP8_MEMORY_SIZE   4096
#define CHIP8_REGISTERS     16
#define CHIP8_STACK_SIZE    16
#define CHIP8_KEYS          16
#define CHIP8_WIDTH         64
#define CHIP8_HEIGHT        32
#define CHIP8_PROGRAM_START 0x200
#define CHIP8_FONT_START    0x050

typedef struct {
    uint8_t  memory[CHIP8_MEMORY_SIZE];
    uint8_t  v[CHIP8_REGISTERS];      /* V0 to VF */
    uint16_t i;                       /* index register */
    uint16_t pc;                      /* program counter */
    uint16_t stack[CHIP8_STACK_SIZE];
    uint8_t  sp;                      /* stack pointer */
    uint8_t  delay_timer;
    uint8_t  sound_timer;
    uint8_t  display[CHIP8_WIDTH * CHIP8_HEIGHT];
    uint8_t  keys[CHIP8_KEYS];
    bool     draw_flag;               /* set when the screen changes */
} Chip8;

/* Clear all state, load the font at CHIP8_FONT_START, set PC to CHIP8_PROGRAM_START. */
void chip8_init(Chip8 *c);

/* Load a ROM file into memory at CHIP8_PROGRAM_START. Returns false on failure. */
bool chip8_load_rom(Chip8 *c, const char *path);

/* Fetch, decode and execute one instruction. */
void chip8_cycle(Chip8 *c);

/* Decrement the delay and sound timers. Call 60 times per second. */
void chip8_tick_timers(Chip8 *c);

#endif /* CHIP8_H */
