#include "heap.h"
#include "gtmenu_internal.h"
#include "page_table.h"

void free_page_table(PageTable *table);

void free_page_node(int node)
{
    int payload;
    int v2;

    payload = *(int *)node;
    if (*(int *)payload == 0x8004) {
        free_page_table(payload);
        v2 = *(int *)node;
    } else {
        v2 = payload;
    }
    heap_free((void *)v2);
    heap_free((void *)node);
}
