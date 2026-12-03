#if defined(VERSION_US) || defined(VERSION_EU)
extern signed char blink_on;
extern char g_gtos_replay_selected_blocks_eu[];
extern signed char g_gtmain_eu_mc_replay_max_blocks;
extern char g_gtmain_eu_mc_replay_blocks_hdr[];
int menu_palette_color(int index, int level);
int pack_gray_rgb(int gray);
void mc_dialog_draw_two_lines_us(int ot, int x, int y, int first, int second, int fade);
int draw_arrow_right(int ot, int x, int y, int color);
void draw_arrow_left(int ot, int x, int y, int color);
void bmp_font_select(int font);
void font_set_code(int code);
void bmp_font_set_color(unsigned int rgb);
int font_string_width_gtos(int font, char *s);
int bmp_font_draw_string(int ot, int x, int y, int str);

void mc_draw_replay_blocks(int ot, int x, int y, int fb_y, int fade)
{
    char text[4] = "\0\0\0";
    char blocks;
    int offset;
    int color;

    mc_dialog_draw_two_lines_us(ot, x, y, g_gtmain_eu_mc_replay_blocks_hdr, g_gtmain_eu_mc_replay_blocks_hdr + 27, fade);
    blocks = g_gtos_replay_selected_blocks_eu[0];
    if (blocks >= 10) {
        text[0] = '1';
        text[1] = blocks + '0' - 10;
    } else {
        text[0] = blocks + '0';
    }
    font_set_code(0);
    bmp_font_set_color(pack_gray_rgb(fade >> 1));
    bmp_font_select(2);
    offset = (font_string_width_gtos(2, text) >> 1) - 160;
    bmp_font_draw_string(ot, x - offset, y + 150, text);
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
