#include "gtmain_internal.h"
#include "race_font.h"

/* Menu poll timing (colour pulse and blink phases) and the kanji cache's enable flag and VRAM rectangle. */

#if !defined(VERSION_US) && !defined(VERSION_EU)
char k_gtmain_podium_rank_color_table[4][4] = {
    { 2, 2, 3, 3 }, { 6, 6, 3, 3 }, { 0, 0, 3, 3 }, { 6, 6, 6, 6 },
};
#endif
char pulse_phase[1] = { 0 };
char kanji_enabled = 0;
int blink_pattern = 0x00ffffff;
char blink_phase[1] = { 0 };
char blink_on = 0;
short kanji_cache_rect[4] = { 0x180, 0x80, 0x40, 0x80 };

#if defined(VERSION_US) || defined(VERSION_EU)

#endif

void kanji_enable(void)
{
    kanji_enabled = 1;
}

void kanji_disable(void)
{
    kanji_enabled = 0;
}

int fixed_number_text_width(int face, char *str)
{
    int w = 0;
    int d_w, dash_w, other_w;
    unsigned char c;

    switch (face) {
    case RACE_FONT_8:
        d_w = 7; other_w = 3; dash_w = 7;
        break;
    case RACE_FONT_12:
        d_w = 8; other_w = 4; dash_w = 8;
        break;
    case RACE_FONT_24:
    default:
        d_w = 13; other_w = 5; dash_w = 9;
        break;
    }
    while ((c = *str++) != 0) {
        if ((unsigned char)(c - '0') < 10) {
            w += d_w;
        } else if ((signed char)c == '-') {
            w += dash_w;
        } else {
            w += other_w;
        }
    }
    return w;
}
