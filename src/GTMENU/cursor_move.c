#include "gtmenu_internal.h"
#include "nav_rect.h"

void cursor_move_to_rect(int idx)
{
    NavRect *r;

    g_gtmenu_cursor_gliding = 1;
    g_gtmenu_cursor_focused_idx = idx;
    r = &g_gtmenu_nav_rects[idx];
    g_gtmenu_cursor_target_x = r->x + (r->w >> 1);
    g_gtmenu_cursor_target_y = r->y + (r->h >> 1);
}

int g_gtmenu_cursor_gliding = 0;
extern int g_gtmenu_nav_rect_count;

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
extern void cursor_snap_to_rect(int idx);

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

extern int g_gtmenu_cursor_gliding;
static short k_gtmenu_nav_dir_vectors[10][2] = {
    { 0, 0 },
    { -2896, 2896 },
    { 0, 4096 },
    { 2896, 2896 },
    { -4096, 0 },
    { 0, 0 },
    { 4096, 0 },
    { -2896, -2896 },
    { 0, -4096 },
    { 2896, -2896 },
};
extern int g_gtmenu_cursor_cur_x;
extern int g_gtmenu_cursor_cur_y;
extern NavRect *g_gtmenu_nav_rects;

void cursor_move_to_rect(int idx);
int fixed_sqrt(unsigned int value, int fraction);

int cursor_navigate_dir_gtmenu(int direction)
{
    NavRect *rects = g_gtmenu_nav_rects;
    int count = g_gtmenu_nav_rect_count;
    short *dir = k_gtmenu_nav_dir_vectors[direction];
    int best_idx = -1;
    int dx_dir = dir[0];
    int cur_x = g_gtmenu_cursor_cur_x;
    int cur_y = g_gtmenu_cursor_cur_y;
    int best_score = 0;
    int dy_dir = dir[1];
    int i;
    int res;

    for (i = 0; i < count; i++, rects++) {
        int rx = rects->x;
        int rw = rects->w;
        int ry = rects->y;
        int rh = rects->h;
        if ((unsigned int)(cur_x - rx) >= (unsigned int)rw || (unsigned int)(cur_y - ry) >= (unsigned int)rh) {
            int dx = rx + (rw >> 1) - cur_x;
            int dy = ry + (rh >> 1) - cur_y;
            int dist = fixed_sqrt(dx * dx + dy * dy, 0);
            if (dist != 0) {
                int nx = (dx << 12) / dist;
                int ny = (dy << 12) / dist;
                int dot = ((dx_dir * nx) >> 12) + ((dy_dir * ny) >> 12);
                int inv = 0x1000000 / dist;
                if (dot >= 0) {
                    int j;
                    int score;
                    for (j = 1; j < 2; j++) {
                        dot = (dot * dot) >> 12;
                    }
                    score = (int)(((long long)inv * (long long)dot) >> 12);
                    if (best_score < score) {
                        best_score = score;
                        best_idx = i;
                    }
                }
            }
        }
    }
    res = best_idx;
    if (res >= 0) {
        cursor_move_to_rect(res);
    } else {
        g_gtmenu_cursor_gliding = 1;
        g_gtmenu_cursor_cur_x += (dir[0] * 16) >> 12;
        g_gtmenu_cursor_cur_y += (dir[1] * 16) >> 12;
    }
    return res;
}
