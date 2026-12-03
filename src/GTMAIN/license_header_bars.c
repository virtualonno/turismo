/* Box coordinates are x0, y0, x1, y1. */
void draw_transmission_box(unsigned int *ot, unsigned int color, const char *label,
                           const short box[4], int x);
#include "gtmain_internal.h"

extern short g_gtmain_license_hdr_bar_rect[4], g_gtmain_license_subhdr_rect[4], g_gtmain_license_footer_rect[4], g_gtmain_license_divider_line[4];
int draw_rect_poly();
void *draw_line_f2(unsigned int *ot, unsigned int *coords, unsigned int color);

int draw_license_header_bars(int ot)
{
    draw_line_f2(ot, (int)g_gtmain_license_divider_line, 0xff);
    draw_rect_poly(ot, (int)g_gtmain_license_hdr_bar_rect, 0xaa162c);
    draw_rect_poly(ot, (int)g_gtmain_license_subhdr_rect, 0);
    return draw_rect_poly(ot, (int)g_gtmain_license_footer_rect, 0);
}

/* AT and MT boxes on the license test screen. */

void font_set_face(int);
void font_set_tint(unsigned int);
int font_string_width(int, char *);
int font_print_string(int, int, int, int);
void *draw_rect_outline(void *ot, const void *rect, unsigned int color);

enum { TRANSMISSION_BOX_FONT = 1 };

void draw_transmission_box(unsigned int *ot, unsigned int color, const char *label,
                           const short box[4], int x)
{
    int space;

    font_set_face(TRANSMISSION_BOX_FONT);
    font_set_tint(0x808080);
    space = 0x60 - font_string_width(TRANSMISSION_BOX_FONT, (char *)label);
    font_print_string((int)ot, x + space / 2, 0xd5, (int)label);
    draw_rect_outline(ot, (unsigned int *)box, 0x404040);
    draw_rect_poly(ot, (unsigned int *)box, color);
}

#if defined(VERSION_US) || defined(VERSION_EU)
char g_gtmain_default_steer_axis_cal[4] = { (char)128, 37, 120, 0 };
char g_gtmain_default_pedal_axis_cal[4] = { 0, (char)255, 0, 0 };
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
unsigned char g_gtmain_license_ui_phase = 0;
#else
extern unsigned char g_gtmain_license_ui_phase;
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
signed char license_scroll_reverse = 0;
signed char license_scroll_repeat = 0;
asm("\t.globl g_gtmain_license_ui_choice\ng_gtmain_license_ui_choice = license_scroll_reverse\n"
    "\t.globl g_gtmain_license_ui_choice_count\ng_gtmain_license_ui_choice_count = license_scroll_repeat\n");
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
signed char g_gtmain_license_desc_scroll_row = 0;
#else
extern signed char g_gtmain_license_desc_scroll_row;
asm("\t.extern\tg_gtmain_license_ui_phase, 1\n"
    "\t.extern\tg_gtmain_license_desc_scroll_row, 1\n");
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
#define SCROLL_STEP 12
#else
#define SCROLL_STEP 18
#endif

extern signed char g_gtmain_license_ui_choice;
extern short g_gtmain_license_at_btn_rect[4], g_gtmain_license_mt_btn_rect[4];

void init_glyph_cache(void);
int license_cursor_colour(int);
void draw_description_panel(int, int);
void shade_description_panel(int);
void draw_license_title(int);
void draw_license_examination(int);
void font_set_mode(int);

void draw_license_briefing_screen(int ot, int at_label, int mt_label, int desc_text)
{
    int left;
    int right;
    int swap_color;

#if !defined(VERSION_US) && !defined(VERSION_EU)
    init_glyph_cache();
#endif
    left = license_cursor_colour(0);
    right = 0;
    if (g_gtmain_license_ui_choice != 0) {
        swap_color = left;
        left = right;
        right = swap_color;
    }
    draw_transmission_box((unsigned int *)ot, left, (const char *)at_label, g_gtmain_license_at_btn_rect, 64);
    draw_transmission_box((unsigned int *)ot, right, (const char *)mt_label, g_gtmain_license_mt_btn_rect, 160);
    draw_description_panel(ot, desc_text);
    shade_description_panel(ot);
    font_set_mode(2);
    draw_license_title(ot);
    draw_license_examination(ot);
    font_set_mode(0);
    draw_license_header_bars(ot);
}

void update_license_scroll(void)
{
    int vel = g_gtmain_license_desc_scroll_vel;
    int pos = g_gtmain_license_desc_scroll_subpx;
    int n = g_gtmain_license_desc_scroll_row;

    pos += vel;
    if (pos >= SCROLL_STEP) {
        pos = 0;
        vel = 0;
        n++;
    }
    if (pos <= -SCROLL_STEP) {
        pos = 0;
        vel = 0;
        n--;
    }
    g_gtmain_license_desc_scroll_vel = vel;
    g_gtmain_license_desc_scroll_subpx = pos;
    g_gtmain_license_desc_scroll_row = n;
}

void tick_license_cursor_blink(void)
{
    g_gtmain_license_ui_phase++;
}
