#ifndef AUDIO_H
#define AUDIO_H

#include <stdbool.h>

bool audio_init(void);

/* Start or stop the beep. Call with sound_timer > 0 each frame. */
void audio_set_beep(bool on);

void audio_destroy(void);

#endif /* AUDIO_H */
