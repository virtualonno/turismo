#include "gt_config.h"
#include "region.h"
#include "page_draw.h"
#include "menu_draw_area.h"
#include "gtmenu_internal.h"
#include "page_node.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

/* Draw the current menu page into the ordering table. */

void draw_page_nodes(void *ot, PageNode **head);

void draw_menu_page(int ot)
{
    unsigned short *pos = (unsigned short *)((char *)&g_gtmenu_page_doc_list + 4);
    PageBounds *bounds = (PageBounds *)&pos[40];
    unsigned short *y = &pos[1];

    pos[0] = bounds->left;
    *y = bounds->top;
    draw_page_nodes((void *)ot, *(PageNode ***)&g_gtmenu_page_doc_list);
    set_menu_draw_area((void *)ot);
}

/* Front ordering-table submission and reset. */

static void submit_front_ot(void)
{
    enum { FRONT_BUFFER = 0 };
    int ot;

    ot = get_front_ot();
    set_menu_draw_area((void *)ot);
    disp_draw_ot(FRONT_BUFFER);
    disp_reset_ot(FRONT_BUFFER);
}

/* Menu drawing-area commands. */

void add_draw_area_rect(void *ot, RECT *rect);

void set_menu_draw_area(void *ot)
{
    union {
        RECT rect;
        int origin;
    } clip;

    clip.rect.w = 640;
    clip.origin = 0;
    clip.rect.h = MENU_DISP_HEIGHT;
    add_draw_area_rect(ot, &clip.rect);
}
