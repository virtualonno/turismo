#include "gt_config.h"
#if GT_LOCALE_WEST
extern void mc_dialog_set_font(int brightness);
extern int kanji_string_width(unsigned char *text);
extern void draw_kanji_string(void *ot, int x, int y, unsigned char *str);

void mc_draw_notice(int ot, int x, int y, int text, int fade)
{
    int offset;

    mc_dialog_set_font(fade);
    offset = (kanji_string_width(text) >> 1) - 160;
    draw_kanji_string(ot, x - offset, y + 114, text);
}
#endif
