#ifdef VERSION_US
char *crt_strcpy(char *, const char *);
int crt_sprintf_gtos_alias(char *buf, const char *fmt, ...);

char *format_lap_time_us(char *text, unsigned int time)
{
    int ms, sec, min, hr;

    if (time == 0 || time == 0xffffffffU) {
        return crt_strcpy(text, "--:--:---");
    }
    if (time > 35999999) {
        time = 35999999;
    }
    ms = time;
    sec = ms / 1000;
    min = sec / 60;
    ms -= sec * 1000;
    sec -= min * 60;
    hr = min / 60;
    min -= hr * 60;
    if (hr == 0) {
        crt_sprintf_gtos_alias(text, "%2d:%02d:%03d", min, sec, ms);
    } else {
        crt_sprintf_gtos_alias(text, "%d-%02d'%02d\"%d", hr, min, sec, ms / 100);
    }
    return text;
}
#endif

#ifdef VERSION_EU
extern int crt_sprintf_gtos_alias(char *buf, const char *fmt, ...);
extern char *crt_strcpy(char *dest, const char *src);

char *format_lap_time_eu(char *dest, unsigned int time)
{
    int ms, sec, min, hr;

    if (time == 0 || time == (unsigned int)-1) {
        return crt_strcpy(dest, "--:--:---");
    }
    if (time > 35999999) {
        time = 35999999;
    }
    ms = time;
    sec = ms / 1000;
    min = sec / 60;
    ms -= sec * 1000;
    sec -= min * 60;
    hr = min / 60;
    min -= hr * 60;
    if (hr == 0) {
        crt_sprintf_gtos_alias(dest, "%2d:%02d:%03d", min, sec, ms);
    } else {
        crt_sprintf_gtos_alias(dest, "%d-%02d'%02d\"%d", hr, min, sec, ms / 100);
    }
    return dest;
}
asm("\t.globl\tformat_lap_time_us\nformat_lap_time_us = format_lap_time_eu\n");
#endif
