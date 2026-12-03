typedef struct MenuHitRect {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
} MenuHitRect;

int g_gtmenu_cursor_gliding = 0;
extern int g_gtmenu_cursor_target_y;
extern int g_gtmenu_cursor_cur_x;
extern int g_gtmenu_nav_rect_count;
extern int g_gtmenu_cursor_cur_y;
extern int g_gtmenu_cursor_focused_idx;
extern MenuHitRect *g_gtmenu_nav_rects;
extern int g_gtmenu_cursor_target_x;

int cursor_hit_test_rects(int x, int y)
{
    int i;
    int count = g_gtmenu_nav_rect_count;

    g_gtmenu_cursor_cur_x = x;
    g_gtmenu_cursor_cur_y = y;
    g_gtmenu_cursor_target_x = x;
    g_gtmenu_cursor_target_y = y;
    g_gtmenu_cursor_focused_idx = -1;

    for (i = 0; i < count; i++) {
        if (x >= g_gtmenu_nav_rects[i].x && x < g_gtmenu_nav_rects[i].x + g_gtmenu_nav_rects[i].w &&
            y >= g_gtmenu_nav_rects[i].y && y < g_gtmenu_nav_rects[i].y + g_gtmenu_nav_rects[i].h) {
            g_gtmenu_cursor_focused_idx = i;
            g_gtmenu_cursor_gliding = 0;
            return i;
        }
    }
    return -1;
}


extern int g_gtmenu_cursor_gliding;
extern void cursor_snap_to_rect(int);

int cursor_snap_nearest_rect(int x, int y)
{
    int best = -1;
    int closest = 0x10000;
    int count = g_gtmenu_nav_rect_count;
    int i;
    for (i = 0; i < count; i++) {
        int cx = g_gtmenu_nav_rects[i].x + g_gtmenu_nav_rects[i].w / 2;
        int cy = g_gtmenu_nav_rects[i].y + g_gtmenu_nav_rects[i].h / 2;
        int dx, dy, m, d;
        /* kept: the plain form compiles differently */
        __asm__ volatile("");
        dx = x - cx;
        dy = y - cy;
        if (dx < 0) dx = -dx;
        if (dy < 0) dy = -dy;
        m = dx;
        if (dy < dx) m = dy;
        d = dx + dy - (m >> 1);
        if (d < closest) {
            best = i;
            closest = d;
        }
    }
    /* kept: extends x live range past the loop to preserve register assignment */
    __asm__("" : : "r"(x));
    if (best == -1) {
        return -1;
    }
    cursor_snap_to_rect(best);
    g_gtmenu_cursor_gliding = 0;
    return best;
}


void cursor_update_glide(void)
{
    int oldx;
    int oldy;
    int dstx;
    int dsty;
    int nx;
    int ny;

    if (g_gtmenu_cursor_gliding == 0) {
        return;
    }
    if (g_gtmenu_cursor_cur_x == g_gtmenu_cursor_target_x && g_gtmenu_cursor_cur_y == g_gtmenu_cursor_target_y) {
        g_gtmenu_cursor_gliding = 0;
    }
    oldx = g_gtmenu_cursor_cur_x;
    dstx = g_gtmenu_cursor_target_x;
    nx = (oldx * 2 + dstx) / 3;
    oldy = g_gtmenu_cursor_cur_y;
    dsty = g_gtmenu_cursor_target_y;
    ny = (oldy * 2 + dsty) / 3;
    g_gtmenu_cursor_cur_x = nx;
    g_gtmenu_cursor_cur_y = ny;
    if (oldx == nx) {
        g_gtmenu_cursor_cur_x = dstx;
    }
    if (oldy == g_gtmenu_cursor_cur_y) {
        g_gtmenu_cursor_cur_y = g_gtmenu_cursor_target_y;
    }
}
