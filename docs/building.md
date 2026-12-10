# Building and Setup

The emulator needs a C compiler and SDL2. It is written in C99 and should build with gcc or clang on Linux, macOS and Windows.

## 1. Install the tools

### Ubuntu / Debian

```sh
sudo apt update
sudo apt install build-essential libsdl2-dev
```

### Fedora

```sh
sudo dnf install gcc make SDL2-devel
```

### Arch

```sh
sudo pacman -S base-devel sdl2
```

### macOS

```sh
xcode-select --install
brew install sdl2
```

### Windows (MSYS2)

1. Install MSYS2.
2. Open the **MSYS2 UCRT64** shell and run:

```sh
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-SDL2 make
```

Build from the same UCRT64 shell so the compiler finds SDL2.

### Check the install

```sh
sdl2-config --version     # or: pkg-config --modversion sdl2
```

## 2. Build

Once the source is in, the Makefile does the work:

```sh
make            # release build -> ./chip8
make debug      # with -g and sanitizers
make clean
```

The planned Makefile boils down to this command, which also works on its own:

```sh
cc -std=c99 -Wall -Wextra -O2 src/*.c -o chip8 $(sdl2-config --cflags --libs)
```

For debugging memory bugs, AddressSanitizer is worth turning on:

```sh
cc -std=c99 -Wall -Wextra -g -fsanitize=address,undefined src/*.c -o chip8 $(sdl2-config --cflags --libs)
```

## 3. Run

```sh
./chip8 roms/pong.ch8
```

Planned options:

| Option | Meaning | Default |
|--------|---------|---------|
| `--scale N` | Window scale (64×32 × N) | 10 |
| `--speed N` | Instructions per second | 600 |
| `--quirks vip\|schip` | Which quirk set to use | `vip` |

## 4. Getting ROMs

ROMs are not in this repository. Put `.ch8` files in `roms/`, which Git ignores. Many classic games (Pong, Breakout, Space Invaders, Tetris) are public domain.

Run the test ROMs first. They show which opcodes and quirks are wrong, which is much faster than guessing from a game that looks a bit off.

## Troubleshooting

| Problem | Likely fix |
|---------|------------|
| `SDL.h: No such file or directory` | SDL2 dev package missing, or the `$(sdl2-config --cflags)` part is missing from the command. |
| `undefined reference to SDL_main` (Windows) | Add `-lmingw32 -lSDL2main -lSDL2`, or use `sdl2-config --libs`, which adds them. |
| Window opens and closes at once | The ROM path is wrong or the file failed to load; check the error message. |
| Game runs far too fast or slow | Adjust `--speed`. Timers must stay at 60 Hz whatever the CPU speed. |
| Graphics flicker | Normal for many CHIP-8 games, since they erase and redraw with XOR. |
