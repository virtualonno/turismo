#include "page_node.h"
#include "gt_crt.h"
#include "heap.h"

extern PageParseState g_gtmenu_page_parse_flags;

void begin_page_table(short border, short cellpad, short cellspace, short value)
{
    PageNode *node;
    PageParseState *state;

    node = new_page_node();
    node->data.table = alloc_page_data(PAGE_TABLE_BYTES);
    crt_memset(node->data.raw, 0, PAGE_TABLE_BYTES);
    node->data.table->type = PAGE_NODE_TABLE;
    node->data.table->flags = 0;
    state = &g_gtmenu_page_parse_flags;
    if ((state->flags & 0x800) != 0) {
        node->data.table->flags |= 0x800;
        state->flags &= ~0x800U;
    }
    node->data.table->border = border;
    node->data.table->cellpad = cellpad;
    node->data.table->cellspace = cellspace;
    node->data.table->attr_width = value;
    node->next = 0;
    g_gtmenu_page_parse_flags.table = node;
}

/* Links a cell to the end of the current table's cell list. */


void append_page_cell(PageCell *cell)
{
    if (g_gtmenu_page_parse_flags.table->data.table->tail != 0) {
        g_gtmenu_page_parse_flags.table->data.table->tail->next = cell;
        g_gtmenu_page_parse_flags.table->data.table->tail = cell;
    } else {
        PageTable *table = g_gtmenu_page_parse_flags.table->data.table;
        table->tail = cell;
        table->head = cell;
    }
}

/* Allocates a zeroed table cell with an empty node list. */


PageCell *new_page_cell(void)
{
    PageCell *cell = heap_alloc(sizeof(PageCell));

    crt_memset(cell, 0, sizeof(PageCell));
    cell->tail = 0;
    cell->head = 0;
    return cell;
}
