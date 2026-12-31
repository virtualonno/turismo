#include "font/font_glyph.h"
#if GT_LOCALE_WEST
#ifndef REPLAY_ALLOC_BLOCKS_BYTE
extern char g_gtos_replay_selected_blocks_eu[];
#define REPLAY_ALLOC_BLOCKS_BYTE (g_gtos_replay_selected_blocks_eu[0])
#endif
#ifndef REPLAY_MAX_BLOCKS
extern signed char g_gtmain_eu_mc_replay_max_blocks;
#define REPLAY_MAX_BLOCKS g_gtmain_eu_mc_replay_max_blocks
#endif
extern char g_gtmain_eu_mc_replay_blocks_hdr[];
void draw_arrow_right(int ot, int x, int y, int color);
void draw_arrow_left(int ot, int x, int y, int color);

void mc_draw_replay_blocks(int ot, int x, int y, int fb_y, int fade)
{
    char text[4] = "\0\0\0";
    char blocks;
    int offset;
    int color;

    mc_draw_two_line_notice((unsigned int *)ot, x, y, (unsigned char *)g_gtmain_eu_mc_replay_blocks_hdr, (unsigned char *)(g_gtmain_eu_mc_replay_blocks_hdr + 27), fade);
    blocks = REPLAY_ALLOC_BLOCKS_BYTE;
    if (blocks >= 10) {
        text[0] = '1';
        text[1] = blocks + '0' - 10;
    } else {
        text[0] = blocks + '0';
    }
    font_set_mode(0);
    font_set_tint(menu_gray_color(fade >> 1));
    font_set_face(FONT_FACE_12);
    offset = (font_string_width(FONT_FACE_12, text) >> 1) - 160;
    font_print_string((unsigned int *)ot, x - offset, y + 150, text);
    if (blink_on) {
        color = menu_palette_color(0, fade);
        if (REPLAY_ALLOC_BLOCKS_BYTE >= 3) {
            draw_arrow_left(ot, x + 138, y + 158, color);
        }
        if (REPLAY_ALLOC_BLOCKS_BYTE < REPLAY_MAX_BLOCKS) {
            draw_arrow_right(ot, x + 182, y + 158, color);
        }
    }
}
#endif
