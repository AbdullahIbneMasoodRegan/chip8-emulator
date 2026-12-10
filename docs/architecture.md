# CHIP-8 Architecture

This is a working reference for the emulator: everything the core needs to model, in one place.

## Overview

CHIP-8 is an interpreted language from the mid-1970s, first used on the COSMAC VIP and Telmac 1800 microcomputers. A "CHIP-8 emulator" is really an interpreter for that virtual machine. Its pieces are:

| Part | Size |
|------|------|
| Memory | 4 KB (4096 bytes) |
| General registers | 16 × 8-bit (`V0` to `VF`) |
| Index register | 16-bit (`I`, 12 bits used) |
| Program counter | 16-bit (`PC`) |
| Stack | 16 levels of 16-bit return addresses |
| Stack pointer | 8-bit (`SP`) |
| Delay timer | 8-bit, counts down at 60 Hz |
| Sound timer | 8-bit, counts down at 60 Hz, beeps while non-zero |
| Display | 64 × 32 pixels, monochrome |
| Keypad | 16 keys, `0` to `F` |

## Memory map

```
0x000 ┌──────────────────────────┐
      │ Interpreter area          │  Originally the interpreter itself.
      │ (font sprites go here)    │  Emulators store the font at 0x050.
0x050 │ Built-in font (80 bytes)  │
0x0A0 │                           │
0x200 ├──────────────────────────┤
      │ Program ROM + RAM         │  ROMs are loaded starting here.
      │                           │  Max ROM size: 4096 - 512 = 3584 bytes.
0xFFF └──────────────────────────┘
```

- `PC` starts at `0x200`.
- All instructions are 2 bytes, stored big-endian (high byte first).
- Address operands are 12 bits, so everything fits in `0x000` to `0xFFF`.

## Registers

- **V0 to VE:** general-purpose 8-bit registers.
- **VF:** also a flag register. Arithmetic sets it for carry or borrow, shifts set it to the bit shifted out, and drawing sets it on a collision. Programs should not use it for data.
- **I:** holds memory addresses, mostly for sprites and for `FX33`, `FX55` and `FX65`.
- **PC:** address of the next instruction.
- **SP / stack:** `2NNN` pushes the return address, `00EE` pops it. 16 levels is enough for any real ROM.

## Timers

Both timers are 8-bit values that drop by 1 sixty times a second until they reach 0. This rate is fixed and separate from CPU speed.

- **Delay timer (DT):** programs read it with `FX07` for timing and game speed.
- **Sound timer (ST):** a beep plays for as long as it is above 0.

A typical main loop:

```
every frame (60 times per second):
    run N instructions          # N ≈ 10 gives about 600 instructions per second
    decrement DT and ST if > 0
    redraw the screen if anything changed
    play or stop the beep depending on ST
```

CHIP-8 has no fixed clock speed. About 500 to 700 instructions per second suits most games, so make it adjustable.

## Display

- 64 × 32 pixels, each on or off. Store it as `uint8_t display[64 * 32]` or as bits.
- Drawing is done only with sprites through `DXYN`.
- A sprite is 1 to 15 bytes, each byte one 8-pixel row, most significant bit on the left.
- Sprites are **XOR**ed onto the screen. If any pixel goes from on to off, `VF` is set to 1, otherwise 0. Games use this for collisions.
- The starting position wraps (`X % 64`, `Y % 32`). Pixels that then run past the edge are clipped on the original hardware, though some interpreters wrap them.

### Built-in font

Sixteen 4×5 sprites for hex digits `0` to `F`, 5 bytes each, loaded into memory at `0x050`. `FX29` points `I` at the digit in `VX`.

```c
static const uint8_t chip8_font[80] = {
    0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
    0x20, 0x60, 0x20, 0x20, 0x70, // 1
    0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
    0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
    0x90, 0x90, 0xF0, 0x10, 0x10, // 4
    0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
    0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
    0xF0, 0x10, 0x20, 0x40, 0x40, // 7
    0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
    0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
    0xF0, 0x90, 0xF0, 0x90, 0x90, // A
    0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
    0xF0, 0x80, 0x80, 0x80, 0xF0, // C
    0xE0, 0x90, 0x90, 0x90, 0xE0, // D
    0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
    0xF0, 0x80, 0xF0, 0x80, 0x80  // F
};
```

## Input

A 16-key hex keypad. Keep the state as `uint8_t keys[16]` (1 means pressed).

```
Original keypad    Keyboard mapping
1 2 3 C            1 2 3 4
4 5 6 D            Q W E R
7 8 9 E            A S D F
A 0 B F            Z X C V
```

- `EX9E` and `EXA1` skip based on whether a key is down.
- `FX0A` blocks until a key is pressed (and, on the original machine, released). An easy way to block is to not advance `PC` until a key event arrives.

## Fetch, decode, execute

```c
uint16_t opcode = (memory[pc] << 8) | memory[pc + 1];
pc += 2;

uint8_t  x   = (opcode & 0x0F00) >> 8;  // second nibble: register VX
uint8_t  y   = (opcode & 0x00F0) >> 4;  // third nibble:  register VY
uint8_t  n   =  opcode & 0x000F;        // fourth nibble
uint8_t  nn  =  opcode & 0x00FF;        // low byte
uint16_t nnn =  opcode & 0x0FFF;        // low 12 bits (address)

switch (opcode & 0xF000) { /* first nibble picks the group */ }
```

Notation used below: `NNN` is a 12-bit address, `NN` an 8-bit value, `N` a 4-bit value, `X` and `Y` register numbers.

## Opcode table

| Opcode | Mnemonic | What it does |
|--------|----------|--------------|
| `0NNN` | SYS addr | Call a machine-code routine. Ignored by modern emulators. |
| `00E0` | CLS | Clear the screen. |
| `00EE` | RET | Return from subroutine: pop `PC` from the stack. |
| `1NNN` | JP addr | Jump: `PC = NNN`. |
| `2NNN` | CALL addr | Push `PC`, then `PC = NNN`. |
| `3XNN` | SE VX, NN | Skip next instruction if `VX == NN`. |
| `4XNN` | SNE VX, NN | Skip next instruction if `VX != NN`. |
| `5XY0` | SE VX, VY | Skip next instruction if `VX == VY`. |
| `6XNN` | LD VX, NN | `VX = NN`. |
| `7XNN` | ADD VX, NN | `VX += NN`. No carry, `VF` unchanged. |
| `8XY0` | LD VX, VY | `VX = VY`. |
| `8XY1` | OR VX, VY | `VX |= VY`. * |
| `8XY2` | AND VX, VY | `VX &= VY`. * |
| `8XY3` | XOR VX, VY | `VX ^= VY`. * |
| `8XY4` | ADD VX, VY | `VX += VY`, `VF = 1` on carry, else 0. |
| `8XY5` | SUB VX, VY | `VX -= VY`, `VF = 1` if no borrow (`VX >= VY`), else 0. |
| `8XY6` | SHR VX {, VY} | Shift right by 1, `VF` = bit shifted out. * |
| `8XY7` | SUBN VX, VY | `VX = VY - VX`, `VF = 1` if no borrow (`VY >= VX`), else 0. |
| `8XYE` | SHL VX {, VY} | Shift left by 1, `VF` = bit shifted out. * |
| `9XY0` | SNE VX, VY | Skip next instruction if `VX != VY`. |
| `ANNN` | LD I, addr | `I = NNN`. |
| `BNNN` | JP V0, addr | `PC = NNN + V0`. * |
| `CXNN` | RND VX, NN | `VX = random byte & NN`. |
| `DXYN` | DRW VX, VY, N | Draw an N-byte sprite from memory at `I` at (`VX`, `VY`), XOR mode, `VF` = collision. |
| `EX9E` | SKP VX | Skip next instruction if key `VX` is pressed. |
| `EXA1` | SKNP VX | Skip next instruction if key `VX` is not pressed. |
| `FX07` | LD VX, DT | `VX = DT`. |
| `FX0A` | LD VX, K | Wait for a key press, store the key in `VX`. |
| `FX15` | LD DT, VX | `DT = VX`. |
| `FX18` | LD ST, VX | `ST = VX`. |
| `FX1E` | ADD I, VX | `I += VX`. |
| `FX29` | LD F, VX | `I` = address of the font sprite for digit `VX & 0xF`. |
| `FX33` | LD B, VX | Store the decimal digits of `VX` at `I`, `I+1`, `I+2` (hundreds, tens, ones). |
| `FX55` | LD [I], VX | Store `V0` to `VX` in memory starting at `I`. * |
| `FX65` | LD VX, [I] | Load `V0` to `VX` from memory starting at `I`. * |

`*` marks instructions with a known quirk, described next.

For the flag instructions (`8XY4`, `8XY5`, `8XY6`, `8XY7`, `8XYE`), compute the result and the flag first, then write `VX`, then write `VF`. That way the flag still comes out right when `X` is `F`.

## Quirks

Different CHIP-8 interpreters disagreed on a few details, and ROMs were written for different ones. Making these switchable is the easiest way to run everything.

| Quirk | Original COSMAC VIP | Later (CHIP-48 / SUPER-CHIP) |
|-------|---------------------|------------------------------|
| `8XY6` / `8XYE` shift | `VX = VY` shifted | `VX` shifted in place, `VY` ignored |
| `FX55` / `FX65` | `I` is increased by `X + 1` | `I` is left unchanged |
| `BNNN` | `PC = NNN + V0` | Read as `BXNN`: `PC = XNN + VX` |
| `8XY1` / `8XY2` / `8XY3` | `VF` reset to 0 | `VF` unchanged |
| `DXYN` timing | Waits for the next frame (60 sprites/s max) | Draws at once |
| Sprite at screen edge | Clipped | Clipped (some interpreters wrap) |

A good default is the original COSMAC VIP behaviour, with a setting to switch to the later one.

## Suggested core structure

```c
typedef struct {
    uint8_t  memory[4096];
    uint8_t  v[16];
    uint16_t i;
    uint16_t pc;
    uint16_t stack[16];
    uint8_t  sp;
    uint8_t  delay_timer;
    uint8_t  sound_timer;
    uint8_t  display[64 * 32];
    uint8_t  keys[16];
    bool     draw_flag;     // set when the screen changes
} Chip8;

void chip8_init(Chip8 *c);                       // clear state, load the font, PC = 0x200
bool chip8_load_rom(Chip8 *c, const char *path);
void chip8_cycle(Chip8 *c);                      // fetch, decode, execute one instruction
void chip8_tick_timers(Chip8 *c);                // call at 60 Hz
```

## Looking ahead: Game Boy

The same ideas carry over to the Game Boy, at a larger scale:

| | CHIP-8 | Game Boy (DMG) |
|-|--------|----------------|
| CPU | Virtual, 35 opcodes | Sharp SM83 (Z80-like), ~500 opcodes incl. CB prefix |
| Memory | 4 KB flat | 64 KB address space, cartridge bank switching |
| Display | 64×32, 1-bit | 160×144, 4 shades, tiles, sprites, scrolling |
| Timing | Loose | Cycle-accurate timing matters |
| Sound | One beep | Four channels |

Getting CHIP-8 solid first makes the Game Boy's CPU loop, memory map and frame timing much easier to reason about.
