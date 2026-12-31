#include "../page_node.h"
#include "../gtmenu_internal.h"
#include "../menu_browser_config.h"

/* Appends a node to a page node list: the list's first word is its head, its second its tail. */

int append_page_node(PageNode **list, PageNode *node)
{
    PageNode *tail;

    tail = list[1];
    if (tail != 0) {
        tail->next = node;
        list[1] = node;
    } else {
        list[1] = node;
        list[0] = node;
    }
    return (int)tail;
}

/* Set the menu cursor's first two state bytes, each to whether its argument is non-zero. */

void set_cursor_visibility(int flag1, int flag0)
{
    g_gtmenu_cursor_vis_flags[1] = flag1 != 0;
    g_gtmenu_cursor_vis_flags[0] = flag0 != 0;
}

void reset_cursor_timer(void)
{
    *(short *)&g_gtmenu_cursor_settle_frames = *(short *)&g_gtmenu_browser_config;
}
