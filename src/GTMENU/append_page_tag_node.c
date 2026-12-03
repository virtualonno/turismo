/* Appends a node for a page tag (its type 0x8008 plus the tag) to the current cell inside a
   table and otherwise to the given list. */
#include "page_node.h"
#include "gtmenu_internal.h"


void append_page_tag_node(int list, unsigned char tag)
{
    PageNode *node;
    PageParseState *state;

    node = new_page_node();
    node->data.type = alloc_page_data(8);
    node->data.type[0] = tag + 0x8008;
    node->data.type[1] = 0;
    node->next = 0;
    state = &g_gtmenu_page_parse_flags;
    if ((state->flags & PAGE_PARSE_IN_CELL) != 0) {
        append_page_node((int)&state->cell->head, node);
    } else {
        append_page_node(list, node);
    }
}
