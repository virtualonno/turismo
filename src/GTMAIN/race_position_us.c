#include "race_font.h"
extern char *g_gtmain_ordinal_suffix_table[];
void font_set_face(int font);
void font_set_tint(unsigned int rgb);
int font_print_string(int ot, int x, int y, int text);
void *draw_rect_poly(unsigned int *ot, unsigned int *rect, unsigned int color);

void draw_race_position(int ot, int x, int y, short *box, char *car)
{
    int position;
    char *ordinal;
    char text[2];

    position = car[0x6c9];
    if (position != 0) {
        position -= 1;
    }
    ordinal = g_gtmain_ordinal_suffix_table[position];
    text[0] = position + '1';
    text[1] = 0;
    font_set_tint(0x4080);
    font_set_face(RACE_FONT_24);
    font_print_string(ot, x + 3, y, text);
    font_set_face(RACE_FONT_12);
    font_print_string(ot, x + 16, y + 7, ordinal + 1);
    draw_rect_poly(ot, box, 0);
}
#ifdef VERSION_EU

#endif

#ifdef VERSION_US
/* Player's race position box, left out in time trial and in the championship's test run. */
#include "game_mode.h"

short k_gtmain_us_hud_pos_rects[12] = { 64, 16, 98, 40, 64, 16, 98, 40, 64, 4, 98, 28 };
extern unsigned char g_gtmain_active_event_kind;
extern int g_gtmain_active_stage_phase;
void draw_race_position(int ot, int x, int y, short *box, char *car);

void draw_player_race_position_us(int ot, int car, int unused)
{
    unsigned char mode;

    mode = g_gtmain_active_event_kind;
    if (mode != GAME_MODE_TIME_TRIAL && (mode != GAME_MODE_CHAMPIONSHIP || *(unsigned char *)&g_gtmain_active_stage_phase != 2)) {
        draw_race_position(ot, 0x40, 0x10, (int)k_gtmain_us_hud_pos_rects, car);
    }
}
#endif

#ifdef VERSION_US
asm("\t.globl k_gtmain_us_split_hud_p2_pos_rect\nk_gtmain_us_split_hud_p2_pos_rect = k_gtmain_us_hud_pos_rects + 8\n"
    "\t.globl k_gtmain_us_split_hud_p1_pos_rect\nk_gtmain_us_split_hud_p1_pos_rect = k_gtmain_us_hud_pos_rects + 16\n");
#endif

#ifdef VERSION_EU
/* Player's race position box, left out in time trial and in the championship's test run. */
#include "game_mode.h"

short g_gtmain_eu_hud_pos_rects[12] = { 64, 8, 98, 32, 64, 8, 98, 32, 64, 4, 98, 28 };
extern unsigned char g_gtmain_active_event_kind;
extern int g_gtmain_active_stage_phase;
void draw_race_position(int ot, int x, int y, short *box, char *car);

void draw_player_race_position_eu(int ot, int car, int unused)
{
    unsigned char mode;

    mode = g_gtmain_active_event_kind;
    if (mode != GAME_MODE_TIME_TRIAL && (mode != GAME_MODE_CHAMPIONSHIP || *(unsigned char *)&g_gtmain_active_stage_phase != 2)) {
        draw_race_position(ot, 0x40, 8, (int)g_gtmain_eu_hud_pos_rects, car);
    }
}
#endif

#ifdef VERSION_EU
asm("\t.globl g_gtmain_eu_split_p1_pos_rect\ng_gtmain_eu_split_p1_pos_rect = g_gtmain_eu_hud_pos_rects + 8\n"
    "\t.globl g_gtmain_eu_split_p2_pos_rect\ng_gtmain_eu_split_p2_pos_rect = g_gtmain_eu_hud_pos_rects + 16\n");
#endif
