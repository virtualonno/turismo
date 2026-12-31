/* Draws a label with draw_spaced_text while the kanji cache is enabled. */
#include "gt_config.h"
#include "../gtmain_internal.h"

void draw_kanji_string(unsigned int *ot, int x, int y, unsigned char *text)
{
    if (kanji_enabled == 1) {
        draw_spaced_text(ot, x, y + 2, (const char *)text, 0);
    }
}
#if GT_LOCALE_WEST

#endif
#if GT_LOCALE_WEST

#endif
