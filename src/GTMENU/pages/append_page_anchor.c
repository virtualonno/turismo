/* Appends a type 0x8003 page node holding two strings, to the current cell
   inside a table and otherwise to the given list. */
#include "../page_node.h"
#include "gt_crt.h"
#include "../gtmenu_internal.h"

void append_page_anchor(PageNode **list, int color, char *name, char *tag)
{
    PageNode *node;

    node = new_page_node();
    node->data.image = alloc_page_data(sizeof(PageImage));
    node->data.image->type = 0x8003;
    node->data.image->flags = 0;
    crt_strcpy(node->data.image->name, name);
    crt_strcpy(node->data.image->tag, tag);
    node->data.image->color = color;
    node->next = 0;
    if ((g_gtmenu_page_parse_flags.flags & PAGE_PARSE_IN_CELL) != 0) {
        append_page_node((PageNode **)&g_gtmenu_page_parse_flags.cell->head, node);
    } else {
        append_page_node(list, node);
    }
}
