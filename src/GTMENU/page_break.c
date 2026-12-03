#include "page_break.h"
#include "page_node.h"
#include "gtmenu_internal.h"


void append_page_spaced_break(void *list, int flags)
{
    PageNode *node;
    PageParseState *state;

    node = new_page_node();
    node->data.brk = alloc_page_data(sizeof(PageBreak));
    node->data.brk->type = PAGE_NODE_SPACED_BREAK;
    node->data.brk->flags = flags;
    node->next = 0;
    state = (PageParseState *)g_gtmenu_page_parse_flags;
    if ((state->flags & PAGE_PARSE_IN_CELL) != 0) {
        append_page_node((int)&state->cell->head, (int)node);
    } else {
        append_page_node((int)list, (int)node);
    }
}
