#include "gt_config.h"
#include "../gtos_internal.h"
#include "memcard/mc_screen_state.h"
#if GT_LOCALE_WEST

void mc_draw_notice(MC_DRAW_NOTICE_PARAMS)
{
    int offset;

    mc_dialog_set_font(fade);
    offset = (kanji_string_width(text) >> 1) - 160;
    draw_kanji_string(ot, x - offset, y + 114, text);
}
#endif
