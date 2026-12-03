#include "gtmain_internal.h"
#include "angle_delta.h"

int wrap_angle(int a)
{
    if (a < -2048) {
        do {
            a += 4096;
        } while (a < -2048);
    } else {
        while (a >= 2048) {
            a -= 4096;
        }
    }
    return a;
}

/* Signed angular difference. */


int angle_delta(int angle, int reference)
{
    int delta = wrap_angle(angle) - wrap_angle(reference);

    if (delta >= 2048) {
        delta -= 4096;
    } else if (delta < -2048) {
        delta += 4096;
    }
    return delta;
}
