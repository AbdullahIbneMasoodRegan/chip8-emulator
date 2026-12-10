# CHIP-8 Emulator

A CHIP-8 emulator written in C with SDL2. CHIP-8 is a tiny virtual machine from the 1970s, which makes it a good first emulator: 35 opcodes, 4 KB of memory and a 64×32 black-and-white screen. Once it runs classic games like Pong and Space Invaders, the plan is to move on to a Game Boy emulator.

> Status: planning. The docs are in place and the code comes next.

## Goals

- Run standard CHIP-8 ROMs correctly, including the common test ROMs
- Keep the core readable: one clear fetch, decode and execute loop
- Keep the emulator core separate from SDL2, so the same core can later run in a browser or a debugger
- Learn the basics of emulation (CPU loop, timers, display, input) before taking on the Game Boy

## Features (planned)

- Full CHIP-8 instruction set (35 opcodes)
- 64×32 display scaled up in an SDL2 window
- 16-key keypad mapped to the keyboard
- 60 Hz delay and sound timers, with a beep
- Adjustable CPU speed
- Switches for the well-known "quirks" so different ROMs behave as expected
- Pause, step and reset for debugging

## Building

You need a C compiler (gcc or clang) and SDL2.

```sh
# Ubuntu / Debian
sudo apt install build-essential libsdl2-dev

# macOS
brew install sdl2
```

Then, once the source is in:

```sh
make
./chip8 roms/pong.ch8
```

See [docs/building.md](docs/building.md) for Windows (MSYS2) setup and more detail.

## Controls

The original CHIP-8 keypad is a 4×4 grid of hex keys. It is mapped to the left side of a QWERTY keyboard:

```
CHIP-8 keypad      Keyboard
1 2 3 C            1 2 3 4
4 5 6 D            Q W E R
7 8 9 E            A S D F
A 0 B F            Z X C V
```

| Key | Action |
|-----|--------|
| Esc | Quit |
| P | Pause or resume |
| N | Step one instruction while paused |
| F5 | Reset the ROM |

## Project layout

```
chip8-emulator/
├── src/
│   ├── main.c        # Starts SDL2, loads the ROM, runs the main loop
│   ├── chip8.c/.h    # Emulator core: memory, registers, opcodes, timers
│   ├── display.c/.h  # Draws the 64×32 frame buffer with SDL2
│   ├── input.c/.h    # Maps keyboard events to the 16-key keypad
│   └── audio.c/.h    # Plays the beep while the sound timer runs
├── docs/
│   ├── architecture.md
│   └── building.md
├── roms/             # Put your ROMs here (not committed)
├── Makefile
└── README.md
```

The core (`chip8.c`) does not include SDL2. It exposes the frame buffer, a key array and a `chip8_cycle()` function, and the SDL2 files wrap around it.

## ROMs

No ROMs are included. Many classic CHIP-8 games are in the public domain and easy to find online. Put `.ch8` files in the `roms/` folder; Git ignores them.

For checking correctness, Timendus's CHIP-8 test suite and the classic opcode test ROMs are worth running early and often.

## Roadmap

1. **CHIP-8 core:** memory, registers, fetch/decode/execute, all 35 opcodes
2. **Display and input:** SDL2 window, scaling, keypad mapping
3. **Timers and sound:** 60 Hz timers and a square-wave beep
4. **Accuracy:** pass the test ROMs, add quirk switches
5. **Debugging tools:** pause, step, register and memory view
6. **Extensions (optional):** SUPER-CHIP (128×64 screen, extra opcodes)
7. **Next project:** a Game Boy (DMG) emulator, reusing what was learned here

## Docs

- [CHIP-8 architecture](docs/architecture.md): memory map, registers, timers, display, input and the full opcode table
- [Building and setup](docs/building.md): installing SDL2 and building on Linux, macOS and Windows

## License

No license yet.
