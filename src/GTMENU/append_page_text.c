/* Appends a text node to the current cell inside a table and otherwise to the given list;
   inside a table's caption the text becomes that table's caption instead. */
#include "page_node.h"
#include "append_page_text.h"

int strlen(char *);
int append_page_node(PageNode **list, PageNode *node);

void append_page_text(PageNode **list, char *text, int len)
{
    PageNode *node;
    PageParseState *state;

    if ((g_gtmenu_page_parse_flags.flags & (PAGE_PARSE_IN_CELL | PAGE_PARSE_IN_CAPTION))
        == (PAGE_PARSE_IN_CELL | PAGE_PARSE_IN_CAPTION)) {
        g_gtmenu_page_active_table_node->data.table->caption = (int)text;
        (*(PageNode **)((char *)&g_gtmenu_page_cell_cursor - sizeof(PageNode *)))->data.table->caption_len = strlen(text);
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
        append_page_node((PageNode **)&state->cell->head, node);
    } else {
        append_page_node(list, node);
    }
}

void append_page_tag_node(PageNode **list, unsigned char tag)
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
        append_page_node((PageNode **)&state->cell->head, node);
    } else {
        append_page_node(list, node);
    }
}
