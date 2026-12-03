#include "page_node.h"
#include "heap.h"
#include "gt_crt.h"
#include "gtmenu_internal.h"
/* Allocates a zeroed page node. */


PageNode *new_page_node(void)
{
    PageNode *node;

    node = heap_alloc(sizeof(PageNode));
    crt_memset(node, 0, sizeof(PageNode));
    return node;
}

/* Allocates a page node's data record. */


void *alloc_page_data(int size)
{
    return heap_alloc(size);
}

/* Frees a table's cells and every node in them; the table record is its caller's. */


void free_page_table(PageTable *table)
{
    PageCell *cell = table->head;

    while (cell != 0) {
        PageNode *node = cell->head;
        PageCell *next = cell->next;
        while (node != 0) {
            PageNode *cur = node;
            node = node->next;
            free_page_node(cur);
        }
        heap_free(cell);
        cell = next;
    }
}
