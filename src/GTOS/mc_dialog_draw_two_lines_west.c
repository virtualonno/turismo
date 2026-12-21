#include "gt_config.h"
#include "gtos_internal.h"
#if GT_LOCALE_WEST

void mc_draw_two_line_notice(void *ot, int x, int y, unsigned char *first, unsigned char *second, int fade)
{
    int firstOffset;
    int secondOffset;

    mc_dialog_set_font(fade);
    firstOffset = (kanji_string_width(first) >> 1) - 160;
    draw_kanji_string(ot, x - firstOffset, y + 114, first);
    secondOffset = (kanji_string_width(second) >> 1) - 160;
    draw_kanji_string(ot, x - secondOffset, y + 130, second);
}
#endif
