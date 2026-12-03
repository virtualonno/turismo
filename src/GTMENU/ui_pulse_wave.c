#include "gtmenu_internal.h"

int ui_pulse_wave(int phase)
{
    int wave;

    wave = 0xff - (phase & 0x1ff);
    if (wave < 0) {
        wave = 0 - wave;
    }
    return wave;
}
