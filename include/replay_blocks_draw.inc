#if defined(VERSION_US) || defined(VERSION_EU)
#ifndef GTMAIN_INTERNAL_H
extern signed char blink_on;
#endif
extern char g_gtos_replay_selected_blocks_eu[];
extern signed char g_gtmain_eu_mc_replay_max_blocks;
extern char g_gtmain_eu_mc_replay_blocks_hdr[];
int menu_palette_color(int index, int level);
int menu_gray_color(int gray);
void mc_draw_two_line_notice(void *ot, int x, int y, unsigned char *first, unsigned char *second, int fade);
void draw_arrow_right(int ot, int x, int y, int color);
void draw_arrow_left(int ot, int x, int y, int color);
void font_set_face(int font);
void font_set_mode(int code);
void font_set_tint(unsigned int rgb);
int font_string_width(int font, char *s);
int font_print_string(int ot, int x, int y, int str);

void mc_draw_replay_blocks(int ot, int x, int y, int fb_y, int fade)
{
    char text[4] = "\0\0\0";
    char blocks;
    int offset;
    int color;

    mc_draw_two_line_notice((void *)ot, x, y, (unsigned char *)g_gtmain_eu_mc_replay_blocks_hdr, (unsigned char *)(g_gtmain_eu_mc_replay_blocks_hdr + 27), fade);
    blocks = g_gtos_replay_selected_blocks_eu[0];
    if (blocks >= 10) {
        text[0] = '1';
        text[1] = blocks + '0' - 10;
    } else {
        text[0] = blocks + '0';
    }
    font_set_mode(0);
    font_set_tint(menu_gray_color(fade >> 1));
    font_set_face(2);
    offset = (font_string_width(2, text) >> 1) - 160;
    font_print_string(ot, x - offset, y + 150, text);
    if (blink_on) {
        color = menu_palette_color(0, fade);
        if (g_gtos_replay_selected_blocks_eu[0] >= 3) {
            draw_arrow_left(ot, x + 138, y + 158, color);
        }
        if (g_gtos_replay_selected_blocks_eu[0] < g_gtmain_eu_mc_replay_max_blocks) {
            draw_arrow_right(ot, x + 182, y + 158, color);
        }
    }
}
#endif
