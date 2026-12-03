/* Appends a text node to the current cell inside a table and otherwise to the given list;
   inside a table's caption the text becomes that table's caption instead. */
#include "page_node.h"

extern PageParseState g_gtmenu_page_parse_flags;
extern PageNode *g_gtmenu_page_cell_cursor;
int strlen(char *);
int append_page_node(int list, int node);

void append_page_text(int list, char *text, int len)
{
    PageNode *node;
    PageParseState *state;

    if ((g_gtmenu_page_parse_flags.flags & (PAGE_PARSE_IN_CELL | PAGE_PARSE_IN_CAPTION))
        == (PAGE_PARSE_IN_CELL | PAGE_PARSE_IN_CAPTION)) {
        g_gtmenu_page_active_table_node->data.table->caption = (int)text;
        (&g_gtmenu_page_cell_cursor)[-1]->data.table->caption_len = strlen(text);
        return;
    }
    node = new_page_node();
    node->data.text = alloc_page_data(sizeof(PageText));
    node->data.text->type = PAGE_NODE_TEXT;
    node->data.text->flags = 0;
    node->data.text->len = len;
    node->data.text->text = text;
    node->next = 0;
    state = &g_gtmenu_page_parse_flags;
    if ((state->flags & PAGE_PARSE_IN_CELL) != 0) {
        append_page_node((int)&state->cell->head, node);
    } else {
        append_page_node(list, node);
    }
}
