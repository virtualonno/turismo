#include "heap.h"
#include "gtmenu_internal.h"


void page_layout_free(void)
{
    free_page_nodes();
    heap_free(g_gtmenu_page_doc_list);
    free_page_anchors();
}
