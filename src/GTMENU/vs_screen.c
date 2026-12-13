#include "car_db.h"
#include "font_glyph.h"
#include "game_mode.h"
#include "garage_save.h"
#include "gt_crt.h"
#include "heap.h"
#include "mc_request.h"
#include "menu_box.h"
#include "menu_event.h"
#include "page_draw.h"
#include "region.h"
#include "screen_rect.h"
#include "vs_screen.h"
#include "gtmenu_internal.h"

static const char g_car_code_0[];
static const char g_car_code_1[];
static const char g_car_code_2[];
static const char g_car_code_3[];
static const char g_car_code_4[];
static const char g_car_code_5[];
static const char g_car_code_6[];
static const char g_car_code_7[];
static const char g_car_code_8[];
static const char g_car_code_9[];
static const char g_car_code_10[];
static const char g_car_code_11[];
static const char g_car_code_12[];
static const char g_car_code_13[];
static const char g_car_code_14[];
static const char g_car_code_15[];
static const char g_car_code_16[];
static const char g_car_code_17[];
static const char g_car_code_18[];
static const char g_car_code_19[];
static const char g_car_code_20[];
static const char g_car_code_21[];
static const char g_car_code_22[];
static const char g_car_code_23[];
static const char g_car_code_24[];
static const char g_car_code_25[];
static const char g_car_code_26[];
static const char g_car_code_27[];
static const char g_car_code_28[];
static const char g_car_code_29[];
static const char g_car_code_30[];
static const char g_car_code_31[];
static const char g_car_code_32[];
static const char g_car_code_33[];
static const char g_car_code_34[];
static const char g_car_code_35[];
static const char g_car_code_36[];
static const char g_car_code_37[];
static const char g_car_code_38[];
static const char g_car_code_39[];
static const char g_car_code_40[];
static const char g_car_code_41[];
static const char g_car_code_42[];
static const char g_car_code_43[];
static const char g_car_code_44[];
static const char g_car_code_45[];
static const char g_car_code_46[];
static const char g_car_code_47[];
static const char g_car_code_48[];
static const char g_car_code_49[];
static const char g_car_code_50[];
static const char g_car_code_51[];
static const char g_car_code_52[];
static const char g_car_code_53[];
static const char g_car_code_54[];
static const char g_car_code_55[];
static const char g_car_code_56[];
static const char g_car_code_57[];
static const char g_car_code_58[];
static const char g_car_code_59[];
static const char g_car_code_60[];
static const char g_car_code_61[];
static const char g_car_code_62[];
static const char g_car_code_63[];
static const char g_car_code_64[];
static const char g_car_code_65[];
static const char g_car_code_66[];
static const char g_car_code_67[];
char *g_gtmenu_lightweight_eligible_cars[69] = {
    (char *)g_car_code_0, (char *)g_car_code_1, (char *)g_car_code_2, (char *)g_car_code_3, (char *)g_car_code_4, (char *)g_car_code_5,
    (char *)g_car_code_6, (char *)g_car_code_7, (char *)g_car_code_8, (char *)g_car_code_9, (char *)g_car_code_10, (char *)g_car_code_11,
    (char *)g_car_code_12, (char *)g_car_code_13, (char *)g_car_code_14, (char *)g_car_code_15, (char *)g_car_code_16, (char *)g_car_code_17,
    (char *)g_car_code_18, (char *)g_car_code_19, (char *)g_car_code_20, (char *)g_car_code_21, (char *)g_car_code_22, (char *)g_car_code_23,
    (char *)g_car_code_24, (char *)g_car_code_25, (char *)g_car_code_26, (char *)g_car_code_27, (char *)g_car_code_28, (char *)g_car_code_29,
    (char *)g_car_code_30, (char *)g_car_code_31, (char *)g_car_code_32, (char *)g_car_code_33, (char *)g_car_code_34, (char *)g_car_code_35,
    (char *)g_car_code_36, (char *)g_car_code_37, (char *)g_car_code_38, (char *)g_car_code_39, (char *)g_car_code_40, (char *)g_car_code_41,
    (char *)g_car_code_42, (char *)g_car_code_43, (char *)g_car_code_44, (char *)g_car_code_45, (char *)g_car_code_46, (char *)g_car_code_47,
    (char *)g_car_code_48, (char *)g_car_code_49, (char *)g_car_code_50, (char *)g_car_code_51, (char *)g_car_code_52, (char *)g_car_code_53,
    (char *)g_car_code_54, (char *)g_car_code_55, (char *)g_car_code_56, (char *)g_car_code_57, (char *)g_car_code_58, (char *)g_car_code_59,
    (char *)g_car_code_60, (char *)g_car_code_61, (char *)g_car_code_62, (char *)g_car_code_63, (char *)g_car_code_64, (char *)g_car_code_65,
    (char *)g_car_code_66, (char *)g_car_code_67, 0,
};

struct MenuBounds;
void draw_text_in_box(int ot, struct MenuBounds *box, int color, char *text);
void *draw_rect_outline(void *, const void *, unsigned int);
int ui_pulse_wave(int phase);
void *draw_filled_rect(unsigned int *ot, unsigned int *rect, unsigned int color);

void draw_choice_pair(int unused, int selected, int ot, int box1, int box2, int label1, int label2, int pulse_tick)
{
    int c1;
    int c2;

    draw_text_in_box(ot, box1, 0x00808080, label1);
    c2 = 0;
    draw_text_in_box(ot, box2, 0x00808080, label2);
    draw_rect_outline((void *)ot, (const void *)box1, 0x00808080);
    draw_rect_outline((void *)ot, (const void *)box2, 0x00808080);
    c1 = ui_pulse_wave(pulse_tick << 3) & 0xff;
    c1 |= c1 << 8;
    if (selected != 0) {
        c2 = c1;
        c1 = 0;
    }
    draw_filled_rect(ot, box1, c1);
    draw_filled_rect(ot, box2, c2);
}

static const char g_car_code_67[8] = "adlxr";
static const char g_car_code_66[8] = "adglr";
static const char g_car_code_65[8] = "ademr";
static const char g_car_code_64[8] = "adlxn";
static const char g_car_code_63[8] = "adgln";
static const char g_car_code_62[8] = "ademn";
static const char g_car_code_61[8] = "a-emr";
static const char g_car_code_60[8] = "a-emn";
static const char g_car_code_59[8] = "aminr";
static const char g_car_code_58[8] = "an16r";
static const char g_car_code_57[8] = "aminn";
static const char g_car_code_56[8] = "an16n";
static const char g_car_code_55[8] = "amisr";
static const char g_car_code_54[8] = "amivr";
static const char g_car_code_53[8] = "amisn";
static const char g_car_code_52[8] = "amivn";
static const char g_car_code_51[8] = "as16r";
static const char g_car_code_50[8] = "av16r";
static const char g_car_code_49[8] = "as16n";
static const char g_car_code_48[8] = "av16n";
static const char g_car_code_47[8] = "hcrxr";
static const char g_car_code_46[8] = "hcfor";
static const char g_car_code_45[8] = "hcvor";
static const char g_car_code_44[8] = "hdesr";
static const char g_car_code_43[8] = "hdegr";
static const char g_car_code_42[8] = "hderr";
static const char g_car_code_41[8] = "hdelr";
static const char g_car_code_40[8] = "hcvrr";
static const char g_car_code_39[8] = "hcvnr";
static const char g_car_code_38[8] = "hcfnr";
static const char g_car_code_37[8] = "hinrr";
static const char g_car_code_36[8] = "hinsr";
static const char g_car_code_35[8] = "hcrxn";
static const char g_car_code_34[8] = "hcfon";
static const char g_car_code_33[8] = "hcvon";
static const char g_car_code_32[8] = "hdesn";
static const char g_car_code_31[8] = "hdegn";
static const char g_car_code_30[8] = "hdern";
static const char g_car_code_29[8] = "hdeln";
static const char g_car_code_28[8] = "hcvrn";
static const char g_car_code_27[8] = "hcvnn";
static const char g_car_code_26[8] = "hcfnn";
static const char g_car_code_25[8] = "hinrn";
static const char g_car_code_24[8] = "hinsn";
static const char g_car_code_23[8] = "mmgor";
static const char g_car_code_22[8] = "mmgrr";
static const char g_car_code_21[8] = "mmgon";
static const char g_car_code_20[8] = "mmgrn";
static const char g_car_code_19[8] = "mftnr";
static const char g_car_code_18[8] = "mftxr";
static const char g_car_code_17[8] = "mftgr";
static const char g_car_code_16[8] = "mftor";
static const char g_car_code_15[8] = "mftrr";
static const char g_car_code_14[8] = "mftnn";
static const char g_car_code_13[8] = "mftxn";
static const char g_car_code_12[8] = "mftgn";
static const char g_car_code_11[8] = "mfton";
static const char g_car_code_10[8] = "mftrn";
static const char g_car_code_9[8] = "ttror";
static const char g_car_code_8[8] = "tlvor";
static const char g_car_code_7[8] = "ttron";
static const char g_car_code_6[8] = "tlvon";
static const char g_car_code_5[8] = "ttrnr";
static const char g_car_code_4[8] = "tlevr";
static const char g_car_code_3[8] = "tstlr";
static const char g_car_code_2[8] = "ttrnn";
static const char g_car_code_1[8] = "tlevn";
static const char g_car_code_0[8] = "tstln";

void draw_text_centered(int ot, struct MenuBounds *bounds, int y, unsigned int color, char *text);

#if !defined(VERSION_US) && !defined(VERSION_EU)
const char k_gtmenu_vs_mc_slot2_jp[20] = "\xa5\xe1\xa5\xe2\xa5\xea\xa1\xbc\xa5\xab\xa1\xbc\xa5\xc9\xa3\xb2";
const char k_gtmenu_vs_mc_slot1_jp[20] = "\xa5\xe1\xa5\xe2\xa5\xea\xa1\xbc\xa5\xab\xa1\xbc\xa5\xc9\xa3\xb1";
const char k_gtmenu_vs_loading_data_jp[32] = "\xa5\xb2\xa1\xbc\xa5\xe0\xa5\xc7\xa1\xbc\xa5\xbf\xa4\xf2\xc6\xc9\xa4\xdf\xb9\xfe\xa4\xf3\xa4\xc7\xa4\xa4\xa4\xde\xa4\xb9";
const char k_gtmenu_vs_checking_mc_jp[32] = "\xa5\xe1\xa5\xe2\xa5\xea\xa1\xbc\xa5\xab\xa1\xbc\xa5\xc9\xa4\xf2\xc4\xb4\xba\xba\xa4\xb7\xa4\xc6\xa4\xa4\xa4\xde\xa4\xb9";
const char k_gtmenu_vs_to_course_select_jp[16] = "\xa5\xb3\xa1\xbc\xa5\xb9\xc1\xaa\xc2\xf2\xa4\xd8";
const char k_gtmenu_vs_please_wait_jp[24] = "\xa4\xb7\xa4\xd0\xa4\xe9\xa4\xaf\xa4\xaa\xc2\xd4\xa4\xc1\xb2\xbc\xa4\xb5\xa4\xa4";
const char k_gtmenu_vs_selection_done_jp[12] = "\xc1\xaa\xc2\xf2\xbd\xaa\xce\xbb";
const char k_gtmenu_vs_select_gear_jp[12] = "\xa5\xae\xa5\xa2\xc1\xaa\xc2\xf2";
const char k_gtmenu_vs_abnormal_exit_jp[12] = "\xb0\xdb\xbe\xef\xbd\xaa\xce\xbb";
const char k_gtmenu_vs_normal_exit_jp[12] = "\xc0\xb5\xbe\xef\xbd\xaa\xce\xbb";
const char k_gtmenu_vs_err_empty_garage_jp[28] = "\xa5\xac\xa5\xec\xa1\xbc\xa5\xb8\xa4\xcb\xbc\xd6\xa4\xac\xa4\xa2\xa4\xea\xa4\xde\xa4\xbb\xa4\xf3";
const char k_gtmenu_vs_err_no_data_jp[28] = "\xa5\xb2\xa1\xbc\xa5\xe0\xa5\xc7\xa1\xbc\xa5\xbf\xa4\xac\xa4\xa2\xa4\xea\xa4\xde\xa4\xbb\xa4\xf3";
const char k_gtmenu_vs_err_corrupt_data_jp[28] = "\xa5\xb2\xa1\xbc\xa5\xe0\xa5\xc7\xa1\xbc\xa5\xbf\xa4\xac\xb2\xf5\xa4\xec\xa4\xc6\xa4\xa4\xa4\xde\xa4\xb9";
const char k_gtmenu_vs_err_load_failed_jp[40] = "\xa5\xb2\xa1\xbc\xa5\xe0\xa5\xc7\xa1\xbc\xa5\xbf\xa4\xce\xc6\xc9\xa4\xdf\xb9\xfe\xa4\xdf\xa4\xcb\xbc\xba\xc7\xd4\xa4\xb7\xa4\xde\xa4\xb7\xa4\xbf";
const char k_gtmenu_vs_err_unformatted_mc_jp[44] = "\xa5\xe1\xa5\xe2\xa5\xea\xa1\xbc\xa5\xab\xa1\xbc\xa5\xc9\xa4\xac\xa5\xd5\xa5\xa9\xa1\xbc\xa5\xde\xa5\xc3\xa5\xc8\xa4\xb5\xa4\xec\xa4\xc6\xa4\xde\xa4\xbb\xa4\xf3";
const char k_gtmenu_vs_err_mc_comm_failed_jp[40] = "\xa5\xe1\xa5\xe2\xa5\xea\xa1\xbc\xa5\xab\xa1\xbc\xa5\xc9\xa4\xc8\xa4\xce\xc4\xcc\xbf\xae\xa4\xcb\xbc\xba\xc7\xd4\xa4\xb7\xa4\xde\xa4\xb7\xa4\xbf";
const char k_gtmenu_vs_err_no_mc_jp[28] = "\xa5\xe1\xa5\xe2\xa5\xea\xa1\xbc\xa5\xab\xa1\xbc\xa5\xc9\xa4\xac\xa4\xa2\xa4\xea\xa4\xde\xa4\xbb\xa4\xf3";
const char k_gtmenu_vs_swap_mc_prompt_jp[28] = {
    165, 225, 165, 226, 165, 234, 161, 188, 165, 171, 161, 188, 165, 201, 164, 242, 184, 242, 180,
    185, 164, 183, 164, 198, 161, 162, 0, 0,
};
const char k_gtmenu_vs_retry_load_prompt_jp[28] = {
    0xa4, 0xe2, 0xa4, 0xa6, 0xb0, 0xec, 0xc5, 0xd9, 0xc6, 0xc9, 0xa4, 0xdf, 0xb9, 0xfe, 0xa4, 0xdf,
    0xa4, 0xde, 0xa4, 0xb9, 0xa4, 0xab, 0xa1, 0xa9, 0x00, 0x00, 0x00, 0x00,
};
const char g_yes_str[4] = "YES";
const char g_exit_str[8] = "EXIT";
int g_gtmenu_vs_panel_bounds_jp[4] = { 0x005d0076, 0x00ed024d, 0x01160076, 0x01a6024d };
char *g_gtmenu_vs_mc_headings_jp[2] = { (char *)k_gtmenu_vs_mc_slot1_jp, (char *)k_gtmenu_vs_mc_slot2_jp };
char *g_gtmenu_vs_state_labels_jp[9] = {
    (char *)k_gtmenu_vs_normal_exit_jp, (char *)k_gtmenu_vs_abnormal_exit_jp, (char *)k_gtmenu_vs_select_gear_jp, (char *)k_gtmenu_vs_selection_done_jp,
    (char *)k_gtmenu_vs_please_wait_jp, (char *)k_gtmenu_vs_to_course_select_jp, (char *)k_gtmenu_vs_please_wait_jp, (char *)k_gtmenu_vs_checking_mc_jp,
    (char *)k_gtmenu_vs_loading_data_jp,
};
char *g_gtmenu_vs_mc_error_labels_jp[8] = {
    (char *)k_gtmenu_vs_please_wait_jp, (char *)k_gtmenu_vs_err_no_mc_jp, (char *)k_gtmenu_vs_err_mc_comm_failed_jp, (char *)k_gtmenu_vs_err_unformatted_mc_jp,
    (char *)k_gtmenu_vs_err_load_failed_jp, (char *)k_gtmenu_vs_err_corrupt_data_jp, (char *)k_gtmenu_vs_err_no_data_jp, (char *)k_gtmenu_vs_err_empty_garage_jp,
};
int g_gtmenu_vs_start_exit_boxes_jp[4] = { 0x004d0101, 0x005d0161, 0x004d0161, 0x005d01c1 };
asm("\t.globl\tg_gtmenu_vs_exit_box_jp\ng_gtmenu_vs_exit_box_jp = g_gtmenu_vs_start_exit_boxes_jp + 8\n");

void vs_draw_card_error(short *menu, int row, int draw, ScreenRect *bounds)
{
    int heading = 0x70;
    int color = 0x7070;
    int choice = menu[row + 16];
    int y;
    int center;
    ScreenRect yes, exit;

    if (choice == 0) {
        heading = 0x707000;
        color = 0x707070;
    }
    y = bounds->y0;
    draw_text_centered(draw, (struct MenuBounds *)bounds, y + 16, heading, g_gtmenu_vs_mc_headings_jp[row]);
    draw_text_centered(draw, (struct MenuBounds *)bounds, y + 40, color, g_gtmenu_vs_mc_error_labels_jp[choice]);
    draw_text_centered(draw, (struct MenuBounds *)bounds, y + 64, color, (char *)k_gtmenu_vs_swap_mc_prompt_jp);
    draw_text_centered(draw, (struct MenuBounds *)bounds, y + 80, color, (char *)k_gtmenu_vs_retry_load_prompt_jp);
    center = (bounds->x0 + bounds->x1) >> 1;
    yes.x0 = center - 96;
    yes.y0 = y + 108;
    yes.x1 = center;
    yes.y1 = y + 132;
    exit = yes;
    exit.x1 = center + 96;
    exit.x0 = center;
    draw_choice_pair((int)menu, menu[row + 1], draw, (int)&yes, (int)&exit, (int)g_yes_str, (int)g_exit_str, menu[0x56b4 / 2]);
}
#else
extern char g_gtmenu_loc_mc_slot1_label[];
extern char g_gtmenu_loc_mc_slot2_label[];
extern char g_gtmenu_loc_mc_status_ok[];
extern char g_gtmenu_loc_mc_status_err[];
extern char g_gtmenu_loc_mc_select_gear[];
extern char g_gtmenu_loc_mc_select_done[];
extern char g_gtmenu_loc_mc_please_wait[];
extern char g_gtmenu_loc_mc_to_course_sel[];
extern char g_gtmenu_loc_mc_checking[];
extern char g_gtmenu_loc_mc_not_inserted[];
extern char g_gtmenu_loc_mc_comm_failed[];
extern char g_gtmenu_loc_mc_unformatted[];
extern char g_gtmenu_loc_mc_loading_data[];
extern char g_gtmenu_loc_mc_no_game_data[];
extern char g_gtmenu_loc_mc_load_failed[];
extern char g_gtmenu_loc_mc_data_corrupt[];
extern char g_gtmenu_loc_mc_swap_retry_prompt[];
extern char g_gtmenu_loc_mc_no_garage_cars[];
#ifdef VERSION_EU
int k_gtmenu_vs_player_boxes[4] = { 0x006d0076, 0x00fd024d, 0x01260076, 0x01b6024d };
#else
int k_gtmenu_vs_player_boxes[4] = { 0x005d0076, 0x00ed024d, 0x01160076, 0x01a6024d };
#endif
char *k_gtmenu_vs_mc_headings[2] = { g_gtmenu_loc_mc_slot1_label, g_gtmenu_loc_mc_slot2_label };
char *k_gtmenu_vs_status_labels[9] = {
    g_gtmenu_loc_mc_status_ok, g_gtmenu_loc_mc_status_err, g_gtmenu_loc_mc_select_gear, g_gtmenu_loc_mc_select_done,
    g_gtmenu_loc_mc_please_wait, g_gtmenu_loc_mc_to_course_sel, g_gtmenu_loc_mc_please_wait, g_gtmenu_loc_mc_checking,
    g_gtmenu_loc_mc_loading_data,
};
char *k_gtmenu_vs_mc_error_labels[8] = {
    g_gtmenu_loc_mc_please_wait, g_gtmenu_loc_mc_not_inserted, g_gtmenu_loc_mc_comm_failed, g_gtmenu_loc_mc_unformatted,
    g_gtmenu_loc_mc_load_failed, g_gtmenu_loc_mc_data_corrupt, g_gtmenu_loc_mc_no_game_data, g_gtmenu_loc_mc_no_garage_cars,
};
#ifdef VERSION_EU
int k_gtmenu_vs_start_btn_box[4] = { 0x005d0101, 0x006d0161, 0x005d0161, 0x006d01c1 };
#else
int k_gtmenu_vs_start_btn_box[4] = { 0x004d0101, 0x005d0161, 0x004d0161, 0x005d01c1 };
#endif
asm("\t.globl\tk_gtmenu_vs_cancel_btn_box\nk_gtmenu_vs_cancel_btn_box = k_gtmenu_vs_start_btn_box + 8\n");

void vs_draw_card_error_west(short *menu, int row, int draw, ScreenRect *bounds)
{
    int heading = 0x70;
    int color = 0x7070;
    int choice = menu[row + 16];
    int y;
    int center;
    ScreenRect yes, exit;
    char *text;

    if (choice == 0) {
        heading = 0x707000;
        color = 0x707070;
    }
    y = bounds->y0;
    draw_text_centered(draw, (struct MenuBounds *)bounds, y + 16, heading, k_gtmenu_vs_mc_headings[row]);
    draw_text_centered(draw, (struct MenuBounds *)bounds, y + 40, color, k_gtmenu_vs_mc_error_labels[choice]);
    text = g_gtmenu_loc_mc_swap_retry_prompt;
    draw_text_centered(draw, (struct MenuBounds *)bounds, y + 64, color, text);
    center = (bounds->x0 + bounds->x1) >> 1;
    yes.x0 = center - 96;
    yes.y0 = y + 108;
    yes.x1 = center;
    yes.y1 = y + 132;
    exit = yes;
    exit.x1 = center + 96;
    exit.x0 = center;
    draw_choice_pair((int)menu, menu[row + 1], draw, (int)&yes, (int)&exit, (int)(text + 79), (int)(text + 83), menu[0x56b4 / 2]);
}
#endif

/* A garage car's name from the car database: its model name, then a space and its suffix name unless that begins with '-'. */

unsigned char *string_table_nth(unsigned char *p, int count);

char *format_car_name(unsigned short *car, char *dst)
{
    struct CarDb *db = car_db_get_table(13);
    CarDbEntry *entries = db->entries;
    char *model;
    char *suffix;

    model = (char *)string_table_nth(db->names->tab[entries[*car & 0xfff].model_name >> 16], entries[*car & 0xfff].model_name & 0xffff) + 1;
    suffix = (char *)string_table_nth(db->names->tab[entries[*car & 0xfff].suffix_name >> 16], entries[*car & 0xfff].suffix_name & 0xffff) + 1;
    crt_strcpy(dst, model);
    if (*suffix != '-') {
        crt_strcat(dst, " ");
        crt_strcat(dst, suffix);
    }
    return dst;
}

/* The VS screen's START/EXIT and AT/MT choices. */

#ifdef VERSION_WEST
extern int k_gtmenu_vs_start_btn_box[];
extern MenuBounds k_gtmenu_vs_cancel_btn_box[];
extern char g_gtmenu_loc_mc_swap_retry_prompt[];
extern char g_gtmenu_loc_trans_at_mt_labels[];
#else
extern const char g_exit_str[];
extern int g_gtmenu_vs_start_exit_boxes_jp[];
extern struct MenuBounds g_gtmenu_vs_exit_box_jp[];
#endif

void draw_start_choice(VsState *vs, int player, int ot)
{
    if (player == 0) {
#ifdef VERSION_WEST
        draw_choice_pair((int)vs, vs->button[0], ot, (int)k_gtmenu_vs_start_btn_box, (int)k_gtmenu_vs_cancel_btn_box,
                      (int)(g_gtmenu_loc_mc_swap_retry_prompt + 91), (int)(g_gtmenu_loc_mc_swap_retry_prompt + 83), vs->frame);
#else
        draw_choice_pair((int)vs, vs->button[0], ot, (int)g_gtmenu_vs_start_exit_boxes_jp, (int)g_gtmenu_vs_exit_box_jp,
                      (int)"START", (int)g_exit_str, vs->frame);
#endif
    }
}

/* One box per player: x0, y0, x1, y1. */
short at_boxes[8] = { 273, 237 + PAL_Y_OFFSET, 353, 253 + PAL_Y_OFFSET, 273, 422 + PAL_Y_OFFSET, 353, 438 + PAL_Y_OFFSET };
short mt_boxes[8] = { 353, 237 + PAL_Y_OFFSET, 433, 253 + PAL_Y_OFFSET, 353, 422 + PAL_Y_OFFSET, 433, 438 + PAL_Y_OFFSET };

void draw_transmission_choice(VsState *vs, int player, int ot, int steady)
{
#ifdef VERSION_WEST
    int choice = ((VsState *)((char *)vs + player * 2))->transmission[0];
    draw_choice_pair((int)vs, choice, ot, (int)&at_boxes[player * 4], (int)&mt_boxes[player * 4],
                     (int)g_gtmenu_loc_trans_at_mt_labels, (int)(g_gtmenu_loc_trans_at_mt_labels + 13), steady ? 0 : vs->frame);
#else
    draw_choice_pair((int)vs, vs->transmission[player], ot, (int)&at_boxes[player * 4], (int)&mt_boxes[player * 4],
                     (int)"AT", (int)"MT", steady ? 0 : vs->frame);
#endif
}

/* The VS screen's garage list for one player: up to nine car names from the row shown first. */

void menu_font_set_color(int color);
void menu_font_select(int id);
void menu_font_draw_text(int ot, int x, int y, char *str_in);

void vs_draw_garage(VsState *vs, int player, int ot, struct MenuBounds *bounds)
{
    char buf[128];
    int top;
    int end;
    int x;
    int i;

    end = vs->garages[player].count;
    top = vs->top[player];
    if (top + 9 < end) {
        end = top + 9;
    }
    menu_font_set_color(0x00808080);
    menu_font_select(MENU_FONT_16);
    x = bounds->left + 2;
    for (i = 0; i < end - top; i++) {
        int y = bounds->top;
        y += i * 16;
        menu_font_draw_text(ot, x, y, format_car_name(vs->garages[player].cars[i + top], buf));
    }
}

/* The VS screen's cursor bar over one player's garage row. */


void vs_draw_cursor(VsState *vs, int player, int ot, struct MenuBounds *bounds, int brightness)
{
    struct MenuBounds bar;
    int y;
    int top;
    int row;
    int level;

    y = bounds->top;
    top = vs->top[player];
    row = vs->car_index[player];
    bar = *bounds;
    y += (row - top) * 16;
    bar.top = y;
    bar.bottom = y + 16;
    level = 255;
    if (brightness < 256) {
        level = brightness & 0xff;
    }
    draw_filled_rect((unsigned int *)ot, (unsigned int *)&bar, level);
}

/* The VS screen's panel for one player, drawn by the player's state. */


#if defined(VERSION_US) || defined(VERSION_EU)
extern int k_gtmenu_vs_player_boxes[];
extern char *k_gtmenu_vs_mc_headings[];
extern char *k_gtmenu_vs_status_labels[];
void draw_start_choice(VsState *vs, int player, int ot);
void draw_transmission_choice(VsState *vs, int player, int ot, int steady);
void vs_draw_card_error_west(short *menu, int row, int draw, ScreenRect *bounds);
#else
extern int g_gtmenu_vs_panel_bounds_jp[];
extern char *g_gtmenu_vs_mc_headings_jp[];
extern char *g_gtmenu_vs_state_labels_jp[];
void draw_start_choice(VsState *vs, int player, int ot);
void draw_transmission_choice(VsState *vs, int player, int ot, int steady);
void vs_draw_card_error(short *menu, int row, int draw, ScreenRect *bounds);
#endif

void vs_draw_player(VsState *vs, int player, int ot)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    struct MenuBounds *bounds = &((struct MenuBounds *)k_gtmenu_vs_player_boxes)[player];
#else
    struct MenuBounds *bounds = &((struct MenuBounds *)g_gtmenu_vs_panel_bounds_jp)[player];
#endif
    int y = bounds->top;
    int brightness = ui_pulse_wave(vs->frame << 3);
    int state = vs->state[player];
    int steady = 0;

    switch (state) {
    case VS_TO_COURSE:
        draw_start_choice(vs, player, ot);
    case VS_CHOSEN:
        steady = 1;
    case VS_CHOOSE_GEAR:
        draw_transmission_choice(vs, player, ot, steady);
        brightness = 256;
    case VS_CHOOSE_CAR:
        vs_draw_garage(vs, player, ot, bounds);
        vs_draw_cursor(vs, player, ot, bounds, brightness);
        break;
    case VS_CARD_ERROR:
#if defined(VERSION_US) || defined(VERSION_EU)
        vs_draw_card_error_west(vs, player, ot, bounds);
#else
        vs_draw_card_error(vs, player, ot, bounds);
#endif
        break;
    case VS_QUIT:
    case VS_CHECK_CARD:
    case VS_READ_CARD:
    case VS_CHECK_DATA:
        if (vs->card != player) {
            brightness = 128;
        }
#if defined(VERSION_US) || defined(VERSION_EU)
        draw_text_centered(ot, bounds, y + 16, ((brightness & 0xff) << 8) | 0x00800000, k_gtmenu_vs_mc_headings[player]);
        draw_text_centered(ot, bounds, y + 64, 0x00808080, k_gtmenu_vs_status_labels[state]);
#else
        draw_text_centered(ot, bounds, y + 16, ((brightness & 0xff) << 8) | 0x00800000, g_gtmenu_vs_mc_headings_jp[player]);
        draw_text_centered(ot, bounds, y + 64, 0x00808080, g_gtmenu_vs_state_labels_jp[state]);
#endif
        break;
    }
}

/* The VS screen's two player panels, drawn each frame. */

void vs_draw_players(VsState *vs, int ot)
{
    menu_font_set_color(0x808080);
    menu_font_select(MENU_FONT_16);
    vs_draw_player(vs, 0, ot);
    vs_draw_player(vs, 1, ot);
    vs->frame += 1;
}

/* The VS screen's draw event: counts down the input delay and draws the panels and the page. */

void vs_screen_draw(VsState *vs, MenuEvent *event)
{
    if (event->type == MENU_EVENT_DRAW) {
        if (vs->input_delay != 0) {
            vs->input_delay--;
        }
        vs_draw_players(vs, event->param);
        draw_menu_page(event->param);
    }
}

/* The VS screen's memory-card reads, one player at a time, and its per-frame update. */

void save_unpack_car_ids(GarageSave *save);
void vs_card_failed(VsState *, int);

void vs_read_card(VsState *vs)
{
    int player = vs->card;
    int state = vs->state[player];
    int error = vs->error[player];
    void *mc = &vs->request;

    switch (state) {
    case VS_CHECK_CARD:
        vs->button[player] = 0;
        vs->top[player] = 0;
        vs->car_index[player] = 0;
        mc_request_queue_check(mc, player * 4);
        state = VS_READ_CARD;
        error = VS_ERROR_NONE;
        break;
    case VS_READ_CARD: {
#ifdef VERSION_US
        const char *save_name = "BASCUS-94194GT";
#elif defined(VERSION_EU)
        const char *save_name = "BESCES-00984GT";
#else
        const char *save_name = "BISCPS-10045GT";
#endif
        switch (mc_request_read(mc, save_name, g_gtmenu_vs_save_buf_ptr, 5)) {
        case MC_IO_ERROR:
            state = VS_CARD_ERROR;
            error = VS_ERROR_READ;
            break;
        case MC_IO_NOT_FOUND:
            state = VS_CARD_ERROR;
            error = VS_ERROR_NO_DATA;
            break;
        default:
            state = VS_CHECK_DATA;
            error = VS_ERROR_NONE;
            break;
        }
        break;
    }
    case VS_CHECK_DATA: {
        struct VsSaveFile {
            unsigned char title_frames[512];
            unsigned char header[12];
            VsGarage garage;
        } *file = (struct VsSaveFile *)g_gtmenu_vs_save_buf_ptr;
        unsigned char *hdr = file->header;
        VsGarage *garage = &file->garage;
        if (save_checksum_ok(hdr) == 0) {
            __asm__("");
            state = VS_CARD_ERROR;
            error = VS_ERROR_CORRUPT;
        } else {
            save_unpack_car_ids(((struct VsSaveFile *)g_gtmenu_vs_save_buf_ptr)->header);
            crt_memcpy(&vs->garages[player], garage, sizeof(*garage));
            if (garage->count == 0) {
                state = VS_CARD_ERROR;
                error = VS_ERROR_NO_CARS;
            } else {
                state = VS_CHOOSE_CAR;
            }
        }
        break;
    }
    }
    vs->state[player] = state;
    vs->error[player] = error;
    if (state < VS_QUIT) {
        if (state >= 0) {
            vs->card = player ^ 1;
        }
    }
}

void vs_card_failed(VsState *vs, int status)
{
    int player;
    int state;
    int error;

    player = vs->card;
    state = vs->state[player];
    error = VS_ERROR_READ;
    if (state >= 0) {
        if (state < VS_CHECK_CARD) {
            goto done;
        }
        if (state == VS_CHECK_DATA) {
            goto store;
        }
    }
    switch (status) {
    case MC_STATUS_NO_CARD:
        error = VS_ERROR_NO_CARD;
        break;
    case MC_STATUS_UNFORMATTED:
        error = VS_ERROR_UNFORMATTED;
        break;
    case MC_STATUS_IO_ERROR:
        error = VS_ERROR_CARD_IO;
        break;
    }
store:
    vs->state[player] = VS_CARD_ERROR;
    vs->error[player] = error;
done:
    mc_request_finish(&vs->request);
}

void vs_screen_update(VsState *vs)
{
    int status;
    int quit;
    MemoryCardRequest *req = &vs->request;

    if (req->state == MC_REQUEST_IDLE) {
        vs_read_card(vs);
    } else {
        switch (status = mc_request_poll(req)) {
        case MC_STATUS_IO_ERROR: case MC_STATUS_NO_CARD: case MC_STATUS_UNFORMATTED:
            vs_card_failed(vs, status);
            /* fall through */
        case MC_STATUS_OK:
            vs_read_card(vs);
            break;
        }
    }
    quit = 0;
    switch (vs->state[0]) {
    case VS_QUIT:
        quit = 1;
        break;
    case VS_CHOOSE_CAR: case VS_CARD_ERROR: case VS_CHOOSE_GEAR: case VS_CHOSEN: case VS_TO_COURSE:
        break;
    default:
        return;
    }
    switch (vs->state[1]) {
    case VS_QUIT:
        quit = 1;
        break;
    case VS_CHOOSE_CAR: case VS_CARD_ERROR: case VS_CHOOSE_GEAR: case VS_CHOSEN: case VS_TO_COURSE:
        break;
    default:
        return;
    }
    if (quit) {
        vs_screen_close();
    }
    if (*(int *)vs->state == (VS_CHOSEN << 16 | VS_CHOSEN)) {
        vs->state[0] = VS_TO_COURSE;
        vs->state[1] = VS_TO_COURSE;
        vs->button[0] = 0;
    }
}

void menu_play_sfx_gtmenu(int id);
void vs_course_open(void);

void vs_player_input(VsState *m, MenuEvent *evt, int player)
{
    int type = evt->type;
    int cur = m->button[player];
    int dir;

    switch (m->state[player]) {
    case VS_CHOOSE_CAR: {
        dir = 0;
        cur = m->car_index[player];
        if ((unsigned int)evt->buttons & 0x0010) {
            dir = -1;
        } else if ((unsigned int)evt->buttons & 0x0040) {
            dir = 1;
        }
        if (dir != 0) {
            int max = m->garages[player].count;
            int sc = m->top[player];
            cur += dir;
            if (cur < 0 || cur >= max) {
                menu_play_sfx_gtmenu(6);
            } else {
                menu_play_sfx_gtmenu(0);
                m->car_index[player] = cur;
                if (cur < sc) {
                    sc = cur;
                } else if (cur >= sc + 8) {
                    sc = cur - 8;
                }
                m->top[player] = sc;
            }
        } else {
            unsigned int btn = evt->buttons;
            if (btn & 0x9000) {
                goto cancel;
            } else if (btn & 0x6000) {
                menu_play_sfx_gtmenu(5);
                m->state[player] = VS_CHOOSE_GEAR;
            }
        }
        break;
    }
    case VS_CARD_ERROR: {
        dir = 0;
        if ((unsigned int)evt->buttons & 0x0080) {
            dir = -1;
        }
        if ((unsigned int)evt->buttons & 0x0020) {
            dir = 1;
        }
        if (dir != 0) {
            cur += dir;
            if (cur >= 0 && cur < 2) {
                menu_play_sfx_gtmenu(0);
                m->button[player] = cur;
            } else {
                menu_play_sfx_gtmenu(6);
            }
        } else if (type == MENU_EVENT_PAD_PRESS) {
            if ((unsigned int)evt->buttons & 0x9000) {
            cancel:
                menu_play_sfx_gtmenu(3);
                m->state[player] = VS_QUIT;
            } else if ((unsigned int)evt->buttons & 0x6000) {
                menu_play_sfx_gtmenu(5);
                m->state[player] = (cur == 0) ? VS_CHECK_CARD : VS_QUIT;
            }
        }
        break;
    }
    case VS_CHOOSE_GEAR: {
        dir = 0;
        cur = m->transmission[player];
        if ((unsigned int)evt->buttons & 0x0080) {
            dir = -1;
        }
        if ((unsigned int)evt->buttons & 0x0020) {
            dir = 1;
        }
        if (dir != 0) {
            cur += dir;
            if (cur >= 0 && cur < 2) {
                menu_play_sfx_gtmenu(0);
                m->transmission[player] = cur;
            } else {
                menu_play_sfx_gtmenu(6);
            }
        } else if (type == MENU_EVENT_PAD_PRESS) {
            if ((unsigned int)evt->buttons & 0x9000) {
                m->state[player] = VS_CHOOSE_CAR;
            } else if ((unsigned int)evt->buttons & 0x6000) {
                menu_play_sfx_gtmenu(5);
                m->state[player] = VS_CHOSEN;
                m->button[player] = 0;
            }
        }
        break;
    }
    case VS_CHOSEN:
    case VS_QUIT:
        break;
    case VS_TO_COURSE: {
        dir = 0;
        if (player != 0) {
            break;
        }
        if ((unsigned int)evt->buttons & 0x0080) {
            dir = -1;
        }
        if ((unsigned int)evt->buttons & 0x0020) {
            dir = 1;
        }
        if (dir != 0) {
            cur += dir;
            if (cur < 0 || cur >= 2) {
                menu_play_sfx_gtmenu(6);
            } else {
                menu_play_sfx_gtmenu(0);
                m->button[player] = cur;
            }
        } else if (type == MENU_EVENT_PAD_PRESS) {
            unsigned int btn = evt->buttons;
            if (btn & 0x9000) {
                goto cancel;
            } else if (btn & 0x6000) {
                menu_play_sfx_gtmenu(5);
                if (m->button[player] != 0) {
                    goto cancel;
                }
                vs_course_open();
            }
        }
        break;
    }
    }
}

/* VS screen: pass a pad press or repeat to the player on that port once the input delay has run out. */


void vs_screen_handle_pad(VsState *vs, MenuEvent *event)
{
    int type;

    type = event->type;
    if (type == MENU_EVENT_PAD_PRESS || type == MENU_EVENT_PAD_REPEAT) {
        if (vs->input_delay == 0) {
            vs_player_input(vs, event, event->param);
        }
    }
}

/* Local view of the VS screen state: its leading bytes up to the 2PBATTLE selection. */
static char *vs_selection_commands[11] = {
    "VS_C1", "VS_C2", "VS_C3", "VS_C4", "VS_C5",
    "VS_C6", "VS_C7", "VS_C8", "VS_C9", "VS_CA", "NONE",
};
int gtmenu_strcasecmp(char *str1, char *str2);

void vs_set_selection(void)
{
    char *command = g_gtmenu_hovered_link_cmd;

    if (command != 0) {
        int i;
        for (i = 0; i < 10; i++) {
            if (gtmenu_strcasecmp(command, vs_selection_commands[i]) == 0) {
                break;
            }
        }
        g_gtmenu_vs_state_ptr->selection = i;
    }
}

void vs_screen_event(int event)
{
    vs_screen_handle_pad(g_gtmenu_vs_state_ptr, (MenuEvent *)event);
    vs_screen_update(g_gtmenu_vs_state_ptr);
    vs_screen_draw(g_gtmenu_vs_state_ptr, (MenuEvent *)event);
}

struct VsState;
extern struct VsState *g_gtmenu_vs_state_ptr;
void vs_screen_close(void);
void vs_start_battle(void);

void vs_course_event(MenuEvent *event)
{
    switch (event->type) {
    case MENU_EVENT_DRAW:
        if (g_gtmenu_vs_state_ptr->input_delay != 0) {
            (g_gtmenu_vs_state_ptr->input_delay)--;
        }
        draw_menu_page(event->param);
        break;
    case MENU_EVENT_PAD_PRESS:
        if ((event->buttons & 0x9000) != 0) {
            menu_play_sfx_gtmenu(3);
            vs_screen_close();
        } else if ((event->buttons & 0x6000) != 0) {
            menu_play_sfx_gtmenu(5);
            vs_set_selection();
            vs_start_battle();
        }
        break;
    }
}

/* Opens the VS screen: its state, the memory-card request that reads both players' cards,
 * the VS.HTM page and the save-data buffer. */

extern unsigned short g_gtmenu_prev_page_id;
extern unsigned short g_gtmenu_cur_page_id;
void load_menu_page(char *page_name);

void vs_screen_open(void)
{
    unsigned short prev;

    g_gtmenu_vs_state_ptr = heap_alloc(22200);
    crt_memset(g_gtmenu_vs_state_ptr, 0, 22200);
    g_gtmenu_vs_state_ptr->state[0] = VS_CHECK_CARD;
    g_gtmenu_vs_state_ptr->state[1] = VS_CHECK_CARD;
    mc_request_init(&g_gtmenu_vs_state_ptr->request);
    prev = g_gtmenu_cur_page_id;
    g_gtmenu_cur_page_id = 46;
    g_gtmenu_prev_page_id = prev;
    load_menu_page("VS.HTM");
    g_gtmenu_vs_save_buf_ptr = heap_alloc(0xa000);
}

void mc_request_finish(void *req);

void vs_screen_free(void)
{
    mc_request_finish((int)g_gtmenu_vs_state_ptr + 0x16);
    heap_free((void *)g_gtmenu_vs_state_ptr);
    heap_free(g_gtmenu_vs_save_buf_ptr);
}


void vs_course_open(void)
{
    unsigned short prev_page;

    scroll_list_set_active_gtmenu(0);
    set_pad2_enabled(0);
    prev_page = *(unsigned short *)&g_gtmenu_cur_page_id;
    g_gtmenu_active_event_handler = (int)vs_course_event;
    *(short *)&g_gtmenu_cur_page_id = 0x296;
    *(short *)&g_gtmenu_prev_page_id = prev_page;
    load_menu_page((int)"vs-course.htm");
    g_gtmenu_vs_state_ptr->input_delay = 4;
}

/* VS screen battle launch: copies chosen gear modes and starts 2P battle. */

extern int g_gtmenu_exit_flags;
void set_game_mode(int mode, int selection, const void *player1, const void *player2, int option);
void gtmenu_set_return_mode(int return_mode);

void vs_start_battle(void)
{
    g_gtmenu_vs_state_ptr->garages[0].cars[g_gtmenu_vs_state_ptr->car_index[0]][93] = g_gtmenu_vs_state_ptr->transmission[0];
    g_gtmenu_vs_state_ptr->garages[1].cars[g_gtmenu_vs_state_ptr->car_index[1]][93] = g_gtmenu_vs_state_ptr->transmission[1];
    set_game_mode(
        GAME_MODE_2P_BATTLE,
        0,
        g_gtmenu_vs_state_ptr->garages[0].cars[g_gtmenu_vs_state_ptr->car_index[0]],
        g_gtmenu_vs_state_ptr->garages[1].cars[g_gtmenu_vs_state_ptr->car_index[1]],
        g_gtmenu_vs_state_ptr->selection
    );
    gtmenu_set_return_mode(5);
    g_gtmenu_exit_flags |= 0x80000002U;
    vs_screen_free();
}

extern int g_gtmenu_vs_prev_handler;
void scroll_list_set_active_gtmenu(int focused);
void set_pad2_enabled(int flag);

void vs_screen_close(void)
{
    vs_screen_free();
    scroll_list_set_active_gtmenu(0);
    set_pad2_enabled(0);
    g_gtmenu_active_event_handler = g_gtmenu_vs_prev_handler;
    g_gtmenu_prev_page_id = g_gtmenu_cur_page_id;
    g_gtmenu_cur_page_id = 12;
    load_menu_page("GTF.HTM");
}

void vs_screen_enter(void)
{
    int *handler;

    set_pad2_enabled(1);
    handler = (int *)&g_gtmenu_active_event_handler;
    g_gtmenu_vs_prev_handler = *handler;
    scroll_list_set_active_gtmenu(1);
    *handler = (int)vs_screen_event;
    vs_screen_open();
}
