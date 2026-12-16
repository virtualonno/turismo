#ifndef GTMENU_ITEM_LIST_H
#define GTMENU_ITEM_LIST_H

/* A shop page's list of heap nodes; every node begins with its prev/next links
 * (a car's node is a CarListItem). */
typedef struct ItemNode {
    struct ItemNode *prev;
    struct ItemNode *next;
} ItemNode;

typedef struct ItemList {
    ItemNode *head;
    ItemNode *tail;
    int count;
    int flags; /* cleared by item_list_init; never read */
} ItemList;

void item_list_init(ItemList *list);
void item_list_clear(ItemList *list);

extern void *garage_get_car(int slot_index);
extern int item_list_primary(void);
extern void shop_build_trade_list(void);

#endif
