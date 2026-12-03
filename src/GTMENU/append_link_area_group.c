struct LinkAreaGroupNode {
    struct LinkAreaGroupNode *next;
};
struct LinkAreaGroupList {
    struct LinkAreaGroupNode *head;
    struct LinkAreaGroupNode *tail;
};
extern struct LinkAreaGroupList g_gtmenu_link_group_list;
extern struct LinkAreaGroupNode *g_gtmenu_link_group_tail;

void append_link_area_group(struct LinkAreaGroupNode *node)
{
    if (g_gtmenu_link_group_list.tail != 0) {
        g_gtmenu_link_group_tail->next = node;
        g_gtmenu_link_group_list.tail = node;
    } else {
        g_gtmenu_link_group_list.tail = node;
        g_gtmenu_link_group_list.head = node;
    }
}
