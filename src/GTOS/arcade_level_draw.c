/* Arcade difficulty screen: draw handler for the difficulty menu over a dimmed background. */
struct MenuHdr;
extern struct MenuHdr g_gtos_arcade_difficulty_menu;
/* Keep int g/b here: unsigned char parameters add an andi 0xff at the call site. */
void draw_menu_background(int ot, int x, int y, int r, int g, int b);
void scroll_menu_draw(void *ot, void *m, int x, int y, int state, int bright, int record_layout, void *layout);

int arcade_level_draw(int ot, int x, int y, int state, int brightness)
{
    int layout[38];

    scroll_menu_draw((void *)(ot + 4), &g_gtos_arcade_difficulty_menu, x + 160, y + 88, state, brightness, 1, layout);
    brightness >>= 1;
    draw_menu_background(ot + 8, x, y, brightness, brightness, brightness);
    return 0;
}
