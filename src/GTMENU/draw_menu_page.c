/* Draw the current menu page into the ordering table. */
#include "page_draw.h"
#include "menu_draw_area.h"
#include "gtmenu_internal.h"
#include "page_node.h"


void draw_page_nodes(void *ot, PageNode **head);

void draw_menu_page(int ot)
{
    unsigned short *pos = (unsigned short *)((char *)&g_gtmenu_page_doc_list + 4);

    pos[0] = pos[40];
    pos[1] = pos[42];
    draw_page_nodes(ot, *(int *)&g_gtmenu_page_doc_list);
    set_menu_draw_area((void *)ot);
}
