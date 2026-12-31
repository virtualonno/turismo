/* Silence all 24 SPU voices, invalidate handles, and flush pending key-offs. */
#include "audio/gt_sound.h"

void voice_stop_all_if_initialized(void)
{
    if (g_sound_initialized != 0) {
        voice_stop_all();
    }
}

void voice_stop_all(void)
{
    int saved = g_sound_initialized;
    int i;
    struct Voice *v;

    g_sound_initialized = 0;
    for (i = 0, v = g_sound_voice_state.voices; i < 24; i++, v++) {
        v->dirty = 2;
        v->vol.word = 0;
        v->stop = 1;
        v->trig = 0;
        v->lock = 0;
        v->active = 0;
        if (v->handle != 0) {
            *v->handle = -1;
            v->handle = 0;
        }
    }
    sound_flush_voices();
    g_sound_initialized = saved;
}
