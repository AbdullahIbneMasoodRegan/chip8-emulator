#include <SDL.h>
#include "audio.h"

bool audio_init(void)
{
    /* TODO: open an audio device with a callback that writes a square wave */
    return true;
}

void audio_set_beep(bool on)
{
    (void)on;
    /* TODO: SDL_PauseAudioDevice(device, !on) */
}

void audio_destroy(void)
{
    /* TODO: close the audio device */
}
