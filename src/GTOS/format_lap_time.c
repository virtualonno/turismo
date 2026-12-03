#include "gt_crt.h"

char *format_lap_time(char *dst, unsigned int time_ms)
{
    int ms, sec, min, hr;

    if (time_ms == 0 || time_ms == 0xffffffff) {
        return crt_strcpy(dst, "--:--:---");
    }
    if (time_ms > 35999999) {
        time_ms = 35999999;
    }
    ms = time_ms;
    sec = ms / 1000;
    min = sec / 60;
    ms -= sec * 1000;
    sec -= min * 60;
    hr = min / 60;
    min -= hr * 60;
    if (hr == 0) {
        crt_sprintf_gtos_alias(dst, "%2d:%02d:%03d", min, sec, ms);
    } else {
        crt_sprintf_gtos_alias(dst, "%d-%02d'%02d\"%d", hr, min, sec, ms / 100);
    }
    return dst;
}
