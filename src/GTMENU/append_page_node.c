/* Appends a node to a page node list: the list's first word is its head, its second its tail. */
#include "page_node.h"
#include "gtmenu_internal.h"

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
