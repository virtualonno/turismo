/* Draws a label with draw_spaced_text while the kanji cache is enabled. */
#include "gtmain_internal.h"

void draw_kanji_string(int ot, int x, int y, unsigned char *text)
{
    if (kanji_enabled == 1) {
        draw_spaced_text(ot, x, y + 2, (int)text, 0);
    }
}
#if defined(VERSION_US) || defined(VERSION_EU)

#endif
#if defined(VERSION_US) || defined(VERSION_EU)

#endif
