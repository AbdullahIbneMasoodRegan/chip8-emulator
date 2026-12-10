#include <stdio.h>
#include <SDL.h>
#include "chip8.h"
#include "display.h"
#include "input.h"
#include "audio.h"

int main(int argc, char *argv[])
{
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <rom.ch8>\n", argv[0]);
        return 1;
    }

    /* TODO:
     * 1. SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_TIMER)
     * 2. chip8_init, chip8_load_rom(argv[1])
     * 3. display_init, audio_init
     * 4. Main loop, 60 times per second:
     *      input_poll (quit when it returns false)
     *      run about 10 chip8_cycle calls
     *      chip8_tick_timers
     *      display_draw if draw_flag is set
     *      audio_set_beep(sound_timer > 0)
     * 5. Clean up and SDL_Quit
     */

    return 0;
}
