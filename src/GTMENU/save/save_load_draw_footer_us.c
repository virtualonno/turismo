#include "gt_config.h"
#include "../menu_box.h"
#include "../gtmenu_internal.h"
#include "../gtmenu_domain_decls.h"
#include "../gtmenu_data_externs.h"

/* Save/load screen: the memory-card "checking" line in its footer box, over darkened choices. */


#if GT_LOCALE_WEST
#include "region.h"
#include "save_load_state.h"
#if GT_LOCALE_EU
#define SL_CHECKING_STR g_gtmenu_eu_loc_mc_checking_str
#else
#define SL_CHECKING_STR g_gtmenu_us_loc_mc_checking_str
#endif

int save_load_draw_checking(int ot)
{
    struct MenuBounds box;

    box.top = 350 + PAL_Y_OFFSET;
    box.right = 640;
    box.left = 0;
    box.bottom = 356 + PAL_Y_OFFSET;
    draw_text_in_box(ot, &box, 0x707070, SL_CHECKING_STR);
    return save_load_darken_choices(ot);
}
#endif

#if GT_LOCALE_WEST

const char load_notfound_htm[20] = "load-notfound.htm";
const char save_formaterror_htm[24] = "save-formaterror.htm";
const char save_full_htm[16] = "save-full.htm";
const char load_error_htm[16] = "load-error.htm";
const char load_format_htm[16] = "load-format.htm";
const char load_cardbreak_htm[20] = "load-cardbreak.htm";
const char load_nocard_htm[16] = "load-nocard.htm";
const char save_formatting_htm[20] = "save-formatting.htm";
const char save_complete_htm[20] = "save-complete.htm";
const char load_loading_htm[20] = "load-loading.htm";
const char save_overwrite_htm[20] = "save-overwrite.htm";
const char load_confirm_htm[20] = "load-confirm.htm";
const char load_htm[12] = "load.htm";
const char save_error_htm[16] = "save-error.htm";
const char save_format_htm[16] = "save-format.htm";
const char save_cardbreak_htm[20] = "save-cardbreak.htm";
const char save_nocard_htm[16] = "save-nocard.htm";
const char save_saving_htm[16] = "save-saving.htm";
const char save_confirm_htm[20] = "save-confirm.htm";
const char save_htm[12] = "save.htm";

struct PulseState;


int g_mc_rect_0[4] = {
    0x00ca007d + PAL_PACKED_Y_OFFSET, 0x0142013f + PAL_PACKED_Y_OFFSET,
    0x00ca0142 + PAL_PACKED_Y_OFFSET, 0x01420204 + PAL_PACKED_Y_OFFSET,
};
int g_mc_rect_1[4] = {
    0x013100e5 + PAL_PACKED_Y_OFFSET, 0x018a013b + PAL_PACKED_Y_OFFSET,
    0x01310142 + PAL_PACKED_Y_OFFSET, 0x018a0198 + PAL_PACKED_Y_OFFSET,
};
int g_mc_rect_2[4] = {
    0x010000a1 + PAL_PACKED_Y_OFFSET, 0x01610109 + PAL_PACKED_Y_OFFSET,
    0x01000180 + PAL_PACKED_Y_OFFSET, 0x016101e8 + PAL_PACKED_Y_OFFSET,
};
int g_mc_rect_3[4] = {
    0x013100e5 + PAL_PACKED_Y_OFFSET, 0x018a013b + PAL_PACKED_Y_OFFSET,
    0x01340142 + PAL_PACKED_Y_OFFSET, 0x018a0198 + PAL_PACKED_Y_OFFSET,
};
int confirm_boxes[4] = {
    11468862 + PAL_PACKED_Y_OFFSET, 19726655 + PAL_PACKED_Y_OFFSET,
    11469122 + PAL_PACKED_Y_OFFSET, 19726915 + PAL_PACKED_Y_OFFSET,
};
int nocard_boxes[4] = {
    13828158 + PAL_PACKED_Y_OFFSET, 20971833 + PAL_PACKED_Y_OFFSET,
    13828409 + PAL_PACKED_Y_OFFSET, 20972084 + PAL_PACKED_Y_OFFSET,
};
int format_boxes[4] = {
    11796590 + PAL_PACKED_Y_OFFSET, 20185406 + PAL_PACKED_Y_OFFSET,
    11796799 + PAL_PACKED_Y_OFFSET, 20185615 + PAL_PACKED_Y_OFFSET,
};
int save_format_boxes[4] = {
    12386400 + PAL_PACKED_Y_OFFSET, 20054334 + PAL_PACKED_Y_OFFSET,
    12386623 + PAL_PACKED_Y_OFFSET, 20054576 + PAL_PACKED_Y_OFFSET,
};
int loading_box[2] = { 0x01250122 + PAL_PACKED_Y_OFFSET, 0x01700167 + PAL_PACKED_Y_OFFSET };

enum {
    SL_WEST_FONT_MAIN = 0
};

enum {
    SL_WEST_PAGE_SELECT_SLOT = 0,
    SL_WEST_PAGE_CONFIRM = 1,
    SL_WEST_PAGE_OVERWRITE = 2,
    SL_WEST_PAGE_ACCESSING = 3,
    SL_WEST_PAGE_NO_CARD = 6,
    SL_WEST_PAGE_CARD_ERROR = 7,
    SL_WEST_PAGE_FORMAT = 8,
    SL_WEST_PAGE_RESULT = 9
};

void save_load_draw_page(int ot)
{
    int boxes;

    menu_font_set_color(0x808080);
    menu_font_select(SL_WEST_FONT_MAIN);
    switch (g_gtmenu_saveload_state.page) {
    case SL_WEST_PAGE_SELECT_SLOT:
        save_load_draw_choice(ot, g_gtmenu_saveload_state.slot);
        break;
    case SL_WEST_PAGE_CONFIRM:
        save_load_darken_other(ot, (int)confirm_boxes, g_gtmenu_saveload_state.slot);
        if (g_gtmenu_saveload_state.checking == 0)
            save_load_draw_choice(ot, g_gtmenu_saveload_state.cursor);
        else {
            save_load_draw_checking(ot);
        }
        break;
    case SL_WEST_PAGE_ACCESSING:
        pulse_box(ot, (int)loading_box, (struct PulseState *)&g_gtmenu_saveload_pulse_state);
        break;
    case SL_WEST_PAGE_NO_CARD:
        save_load_hide_other(ot, (int)nocard_boxes, g_gtmenu_saveload_state.slot);
        break;
    case SL_WEST_PAGE_FORMAT:
        boxes = (int)save_format_boxes;
        if (g_gtmenu_saveload_state.mode == 0)
            boxes = (int)format_boxes;
        save_load_hide_other(ot, boxes, g_gtmenu_saveload_state.slot);
        /* fall through */
    case SL_WEST_PAGE_OVERWRITE:
    case SL_WEST_PAGE_CARD_ERROR:
    case SL_WEST_PAGE_RESULT:
        save_load_draw_choice(ot, g_gtmenu_saveload_state.cursor);
        break;
    }
}
#endif
