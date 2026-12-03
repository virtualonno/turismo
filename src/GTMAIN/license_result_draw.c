#include "race_ctrl.h"
#include "gtmain_internal.h"
#include "race_font.h"

typedef struct {
    short x;
    char *text;
} Label;

extern Label g_gtmain_license_test_result_label;
extern Label g_gtmain_press_any_button_label;
extern Label g_gtmain_license_pass_fail_labels[];
int font_set_face();
int font_set_tint();
int font_print_string();
int format_race_time();
#ifdef VERSION_WEST
int font_string_width();
#endif

int draw_license_result_screen(void)
{
    Label *label;
    int ot;
    char buf[32];
#if defined(VERSION_US) || defined(VERSION_EU)
    int w;
#endif

    label = g_gtmain_license_pass_fail_labels;
    if (g_gtmain_license_test_outcome != 1) {
        label++;
    }
    ot = g_gtmain_ot_cur_prio2_hud;
    draw_license_title(ot);
    draw_license_examination(ot);
    font_set_face(RACE_FONT_12);
    font_set_tint(0x808080);
    font_print_string(ot, g_gtmain_license_test_result_label.x, 0x40, g_gtmain_license_test_result_label.text);
    if (g_gtmain_race_ctrl_state.time < 3600000) {
        format_race_time(buf, g_gtmain_race_ctrl_state.time);
#ifdef VERSION_WEST
        w = font_string_width(2, buf);
        font_print_string(ot, (320 - w) >> 1, 0x90, buf);
#else
        font_print_string(ot, 0x5e, 0x90, "Time");
        font_print_string(ot, 0x9e, 0x90, buf);
#endif
    }
    font_print_string(ot, g_gtmain_press_any_button_label.x, 0xd1, g_gtmain_press_any_button_label.text);
    font_set_face(RACE_FONT_24);
    font_print_string(ot, label->x, 0x60, label->text);
    return draw_license_header_bars(ot);
}
