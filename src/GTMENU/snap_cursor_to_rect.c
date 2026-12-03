/* Move the pointer to the centre of a cursor rect and snap to the rect nearest it. */
#include "nav_rect.h"

typedef struct {
    short x;
    short y;
} PointerPos;

extern int g_gtmenu_nav_rect_state;
extern short g_gtmenu_pointer_x;
int cursor_snap_nearest_rect(int x, int y);

static int snap_cursor_to_rect(int idx)
{
    NavRectList *cur;
    int x;
    int y;

    cur = ((NavRectState *)&g_gtmenu_nav_rect_state)->cur;
    x = cur->rects[idx].x + ((unsigned int)cur->rects[idx].w >> 1);
    ((PointerPos *)&g_gtmenu_pointer_x)->x = x;
    y = cur->rects[idx].y + ((unsigned int)cur->rects[idx].h >> 1);
    ((PointerPos *)&g_gtmenu_pointer_x)->y = y;
    return cursor_snap_nearest_rect(x << 0x10 >> 0x10, y << 0x10 >> 0x10);
}
