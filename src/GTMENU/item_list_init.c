#include "item_list.h"
#include "heap.h"
#include "gt_crt.h"
#include "car_list.h"
#include "gtmenu_internal.h"
/* Shop lists: empty a list. */

void item_list_init(ItemList *list)
{
    list->head = 0;
    list->tail = 0;
    list->cleared_tail_reserved = 0;
    list->count = 0;
}

/* Shop lists: free every node of a list and empty it. */


void item_list_clear(ItemList *list)
{
    ItemNode *p = list->head;

    while (p != 0) {
        ItemNode *cur = p;
        p = p->next;
        heap_free(cur);
    }
    item_list_init(list);
}

struct MenuItemLinkNode {
    struct MenuItemLinkNode *prev;
    struct MenuItemLinkNode *next;
};
struct MenuItemLinkList {
    struct MenuItemLinkNode *head;
    struct MenuItemLinkNode *tail;
    int count;
};

void item_list_append(struct MenuItemLinkList *list, struct MenuItemLinkNode *node)
{
    if (list->head != 0 && list->tail != 0) {
        node->prev = list->tail;
        list->tail->next = node;
        list->tail = node;
    } else {
        list->head = node;
        list->tail = node;
    }
    list->count++;
}

int item_list_alloc_node(void)
{
    int node;

    node = heap_alloc(0x18);
    if (node != 0) {
        crt_memset(node, 0, 0x18);
    }
    return node;
}

/* The trade garage's car list: every car in the trade garage, appended to the primary car
   list. */

int trade_garage_count(void);
char *trade_garage_get_car(int idx);

void car_list_add_trade_garage(void)
{
    struct CarDbEntry *entries;
    int count;
    int i;
    unsigned short *car;
    struct CarListItem *item;
    int list_type;

    entries = car_db_get_table(13)->entries;
    count = trade_garage_count();
    i = 0;
    if (i < count) {
        list_type = 2;
        do {
            car = trade_garage_get_car(i);
            item = item_list_alloc_node();
            item->kind = 0;
            item->list_type = list_type;
            item->entry.car = &entries[*car & 0xfff];
            item->index = i;
            item->price = 0;
            item->not_for_sale = 0;
            item_list_append(g_gtmenu_car_list_primary, item);
            i++;
        } while (i < count);
    }
}
