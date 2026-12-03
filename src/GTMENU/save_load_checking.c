#include "gtmenu_internal.h"

extern const char card_checking_msg[];
extern const char please_wait_msg[];

int save_load_draw_checking(int ot)
{
    draw_kanji_text(ot, 0xc8, 0x154, 0x707070, 0, (int)card_checking_msg);
    draw_kanji_text(ot, 0xf0, 0x168, 0x707070, 0, (int)please_wait_msg);
    return save_load_darken_choices(ot);
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
#include "save_load_state.h"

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
const char card_checking_msg[36] = {
    165, 225, 165, 226, 165, 234, 161, 188, 165, 171, 161, 188, 165, 201, 164, 242, 165, 193, 165,
    167, 165, 195, 165, 175, 195, 230, 164, 199, 164, 185, 161, 163, 0, 0, 0, 0,
};
const char please_wait_msg[24] = {
    164, 183, 164, 208, 164, 233, 164, 175, 164, 170, 194, 212, 164, 193, 178, 188, 164, 181, 164,
    164, 161, 163, 0, 0,
};

int g_mc_rect_0[4] = { 0x00ce009a, 0x013e0128, 0x00ce0154, 0x013e01e4 };
int g_mc_rect_1[4] = { 0x013100e5, 0x018a013b, 0x01310142, 0x018a0198 };
int g_mc_rect_2[4] = { 0x010000a1, 0x01610109, 0x01000180, 0x016101e8 };
int confirm_boxes[4] = { 12058770, 19792178, 12058960, 19792368 };
int nocard_boxes[4] = { 13500562, 21233970, 13500752, 21234160 };
int format_boxes[4] = { 12058768, 19792184, 12058960, 19792368 };
int loading_box[2] = { 0x01250122, 0x01700167 };
struct PulseState;
struct SaveLoadPulseState;
extern struct SaveLoadPulseState g_gtmenu_saveload_pulse_state;

void menu_font_select(int);
void menu_font_set_color(int);
void pulse_box(int, int, struct PulseState *);
void save_load_draw_choice(int, int);
void save_load_darken_other(int, int, int);
int save_load_hide_other(int, int, int);
int save_load_draw_checking(int);

enum {
    SL_JP_FONT_MAIN = 0
};

enum {
    SL_JP_PAGE_SELECT_SLOT = 0,
    SL_JP_PAGE_CONFIRM = 1,
    SL_JP_PAGE_OVERWRITE = 2,
    SL_JP_PAGE_ACCESSING = 3,
    SL_JP_PAGE_NO_CARD = 6,
    SL_JP_PAGE_CARD_ERROR = 7,
    SL_JP_PAGE_FORMAT = 8,
    SL_JP_PAGE_RESULT = 9
};

void save_load_draw_page(int ot)
{
    menu_font_set_color(0x808080);
    menu_font_select(SL_JP_FONT_MAIN);
    switch (g_gtmenu_saveload_state.page) {
    case SL_JP_PAGE_SELECT_SLOT:
        save_load_draw_choice(ot, g_gtmenu_saveload_state.slot);
        break;
    case SL_JP_PAGE_CONFIRM:
        save_load_darken_other(ot, (int)confirm_boxes, g_gtmenu_saveload_state.slot);
        if (g_gtmenu_saveload_state.checking == 0)
            save_load_draw_choice(ot, g_gtmenu_saveload_state.cursor);
        else
            save_load_draw_checking(ot);
        break;
    case SL_JP_PAGE_ACCESSING:
        pulse_box(ot, (int)loading_box, (struct PulseState *)&g_gtmenu_saveload_pulse_state);
        break;
    case SL_JP_PAGE_NO_CARD:
        save_load_hide_other(ot, (int)nocard_boxes, g_gtmenu_saveload_state.slot);
        break;
    case SL_JP_PAGE_FORMAT:
        save_load_hide_other(ot, (int)format_boxes, g_gtmenu_saveload_state.slot);
        /* fall through */
    case SL_JP_PAGE_OVERWRITE:
    case SL_JP_PAGE_CARD_ERROR:
    case SL_JP_PAGE_RESULT:
        save_load_draw_choice(ot, g_gtmenu_saveload_state.cursor);
        break;
    }
}
#endif
