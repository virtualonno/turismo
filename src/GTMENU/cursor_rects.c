#include "gt_crt.h"
#include "nav_rect.h"
#include "gtmenu_internal.h"

extern NavRectState g_gtmenu_nav_rect_state;
extern int g_gtmenu_cursor_cur_x;
extern int g_gtmenu_cursor_cur_y;

static void init_cursor_rect_list(void)
{
    crt_memset(g_gtmenu_nav_rect_state.def.rects, 0, 400);
    g_gtmenu_nav_rect_state.def.count = 0;
    g_gtmenu_nav_rect_state.cur = &g_gtmenu_nav_rect_state.def;
    g_gtmenu_nav_rect_state.def.x = *(unsigned short *)&g_gtmenu_cursor_cur_x;
    g_gtmenu_nav_rect_state.def.y = *(unsigned short *)&g_gtmenu_cursor_cur_y;
}

struct CursorRectListBuf {
    int count;
    int data[1];
};
extern NavRect *g_gtmenu_nav_rects;
extern int g_gtmenu_nav_rect_count;

void set_cursor_rect_list(struct CursorRectListBuf *rect_list)
{
    if (rect_list != 0) {
        g_gtmenu_nav_rect_state.cur = (NavRectList *)rect_list;
        g_gtmenu_nav_rects = (NavRect *)rect_list->data;
        g_gtmenu_nav_rect_count = rect_list->count;
    } else {
        g_gtmenu_nav_rect_state.cur = &g_gtmenu_nav_rect_state.def;
        g_gtmenu_nav_rects = g_gtmenu_nav_rect_state.def.rects;
        g_gtmenu_nav_rect_count = g_gtmenu_nav_rect_state.def.count;
    }
}

extern char g_gtmenu_nav_rect_default_buf[];

int get_default_cursor_rect_list_eu(void)
{
    return (int)g_gtmenu_nav_rect_default_buf;
}

static unsigned char k_gtmenu_dpad_to_dir_table[16] = {
    5, 8, 2, 5, 4, 7, 1, 4, 6, 9, 3, 6, 5, 8, 2, 5
};
static unsigned char k_gtmenu_shoulder_to_dir_table[16] = {
    5, 7, 1, 5, 9, 5, 5, 5, 3, 5, 5, 5, 5, 5, 5, 5
};

int pad_buttons_to_dir9(int buttons)
{
    unsigned short b = buttons;
    int index = 0;

    if (b & 0x10) {
        index |= 1;
    }
    if (b & 0x40) {
        index |= 2;
    }
    if (b & 0x80) {
        index |= 4;
    }
    if (b & 0x20) {
        index |= 8;
    }
    index = k_gtmenu_dpad_to_dir_table[index];
    if (index != 5) {
        return index;
    }

    index = 0;
    if (b & 0x400) {
        index |= 1;
    }
    if (b & 0x100) {
        index |= 2;
    }
    if (b & 0x800) {
        index |= 4;
    }
    if (b & 0x200) {
        index |= 8;
    }
    index = k_gtmenu_shoulder_to_dir_table[index];
    if (index != 5) {
        return index;
    }
    return 5;
}

/* Move the pointer to the centre of a cursor rect and snap to the rect nearest it. */

typedef struct {
    short x;
    short y;
} PointerPos;

extern short g_gtmenu_pointer_x;
int cursor_snap_nearest_rect(int x, int y);

static int snap_cursor_to_rect(int idx)
{
    NavRectList *cur;
    int x;
    int y;

    cur = g_gtmenu_nav_rect_state.cur;
    x = cur->rects[idx].x + ((unsigned int)cur->rects[idx].w >> 1);
    ((PointerPos *)&g_gtmenu_pointer_x)->x = x;
    y = cur->rects[idx].y + ((unsigned int)cur->rects[idx].h >> 1);
    ((PointerPos *)&g_gtmenu_pointer_x)->y = y;
    return cursor_snap_nearest_rect(x << 0x10 >> 0x10, y << 0x10 >> 0x10);
}
