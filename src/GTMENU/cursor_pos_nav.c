#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "link_area.h"
#include "nav_rect.h"
#include "gtmenu_internal.h"

#ifndef VERSION_US
extern short g_gtmenu_pointer_x;
extern short g_gtmenu_pointer_y;
int cursor_hit_test_rects(int x, int y);

int move_cursor_pos(short x, short y)
{
    g_gtmenu_pointer_x = x;
    g_gtmenu_pointer_y = y;
    return cursor_hit_test_rects(x, y);
}
#endif

/* Cursor navigation: save the cursor position in the current rect list. */

extern NavRectState g_gtmenu_nav_rect_state;

void save_cursor_rect_pos(short x, short y)
{
    g_gtmenu_nav_rect_state.cur->x = x;
    g_gtmenu_nav_rect_state.cur->y = y;
}

/* Cursor navigation: read the current rect list's saved cursor position. */

static void load_cursor_rect_pos(int *x, int *y)
{
    *x = g_gtmenu_nav_rect_state.cur->x;
    *y = g_gtmenu_nav_rect_state.cur->y;
}

/* Counts the link areas of every link area group. */

int count_link_areas(void)
{
    struct LinkAreaGroup *group;
    struct LinkArea *area;
    int count;

    count = 0;
    for (group = g_gtmenu_link_group_list.head; group != 0; group = group->next) {
        for (area = group->head; area != 0; area = area->next) {
            ++count;
        }
    }
    return count;
}

struct MenuBoundingRect circle_to_bounding_rect(int pt, int r)
{
    struct MenuBoundingRect res;
    int px = pt;
    int py = pt >> 16;

    res.x = px - r;
    res.y = py - r;
    res.w = (px + r) - (px - r);
    res.h = (py + r) - (py - r);
    return res;
}

/* Whether a point lies inside a rectangle, its right and bottom edges excluded. */

int point_in_rect(RECT *rect, DVECTOR *point)
{
    if ((unsigned int)(point->vx - rect->x) < rect->w) {
        return (unsigned int)(point->vy - rect->y) < rect->h;
    }
    return 0;
}
