#include "gtmain_internal.h"
#include "race_font.h"
/* Fill colour of the selected choice box: red and green rise and fall over 16 frames. */
extern short g_gtmain_footer_choice_blink;

int choice_box_blink_color(int code)
{
    int blink = g_gtmain_footer_choice_blink;
    int level = blink & 7;
    if (blink & 8) {
        level ^= 7;
    }
    level <<= 5;
    return (code << 24) | ((level & 0xff) | ((level & 0xff) << 8));
}

int font_set_face();
int font_set_tint();
int font_print_string(int ot, int x, int y, int text);
void *draw_rect_poly(unsigned int *ot, unsigned int *rect, unsigned int color);
void *draw_rect_outline(void *ot, const void *rect, unsigned int color);

/* box: x0, y0, x1, y1 */
void draw_choice_box(unsigned int *ot, unsigned int fill, const char *label, short *box, int left)
{
    int width;

    font_set_face(RACE_FONT_8);
    font_set_tint(0x808080);
    width = font_string_width(1, label);
    font_print_string(ot, left + (box[2] - box[0] - width) / 2, box[1] + 4, label);
    draw_rect_outline(ot, box, 0x404040);
    draw_rect_poly(ot, box, fill);
}

/* Draws the two choice boxes with the selected one blinking. */

extern short k_gtmain_footer_choice_left_rect[4];
extern short k_gtmain_footer_choice_right_rect[4];

void draw_two_choice_boxes(void *ot, void *left_label, void *right_label)
{
    int left = choice_box_blink_color(0);
    int right = 0;
    if (g_gtmain_footer_choice_index != 0) {
        int blink_color = left;
        left = right;
        right = blink_color;
    }
    draw_choice_box(ot, left, left_label, k_gtmain_footer_choice_left_rect, 64);
    draw_choice_box(ot, right, right_label, k_gtmain_footer_choice_right_rect, 160);
}

/* Two-box choice at the foot of the race screens (replay or next, AT or MT): selection, input, backdrop. */

short g_gtmain_footer_choice_index = 0;
short g_gtmain_footer_choice_blink = 0;
short k_gtmain_footer_choice_left_rect[4] = { 64, 209, 160, 225 };
short k_gtmain_footer_choice_right_rect[4] = { 160, 209, 256, 225 };
#if defined(VERSION_US) || defined(VERSION_EU)
short k_gtmain_footer_backdrop_rect[12] = { 0, 216, 320, 240, 64, 184, 160, 200, 160, 184, 256, 200 };
#else
short k_gtmain_footer_backdrop_rect[4] = { 0, 216, 320, 240 };
short k_gtmain_transmission_left_rect[4] = { 64, 184, 160, 200 };
short k_gtmain_transmission_right_rect[4] = { 160, 184, 256, 200 };
#endif

void draw_choice_footer_bar(int ot)
{
    draw_rect_poly(ot, (int)k_gtmain_footer_backdrop_rect, 0);
}

void choice_box_reset(void)
{
    g_gtmain_footer_choice_blink = 0;
    g_gtmain_footer_choice_index = 0;
}



int choice_box_update_input(void)
{
    unsigned short blink = g_gtmain_footer_choice_blink;
    int selection = g_gtmain_footer_choice_index;
    unsigned short buttons = *(unsigned short *)&g_gtmain_p1_pad_pressed;
    ++blink;
    g_gtmain_footer_choice_blink = blink;
    if (buttons & 0x80) {
        play_race_sfx(0);
        g_gtmain_footer_choice_blink = 0;
        if (--selection == -1)
            selection = 1;
    }
    if (buttons & 0x20) {
        play_race_sfx(0);
        g_gtmain_footer_choice_blink = 0;
        if (++selection >= 2)
            selection = 0;
    }
    g_gtmain_footer_choice_index = selection;
    if (buttons & 0x6000)
        return (short)selection;
    if (buttons & 0x9000)
        return -1;
    return -2;
}

int choice_box_confirm_pressed(void)
{
    return (unsigned char)((*(unsigned short *)&g_gtmain_p1_pad_pressed & 0x6000) != 0);
}


void choice_box_init_transmission(void)
{
    g_gtmain_footer_choice_index = g_gtmain_car0_trans_mode != 0;
}

#if defined(VERSION_US) || defined(VERSION_EU)
asm("\t.globl k_gtmain_transmission_left_rect\nk_gtmain_transmission_left_rect = k_gtmain_footer_backdrop_rect + 8\n"
    "\t.globl k_gtmain_transmission_right_rect\nk_gtmain_transmission_right_rect = k_gtmain_footer_backdrop_rect + 16\n");
#endif
