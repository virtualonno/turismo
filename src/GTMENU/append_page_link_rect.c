struct PageLinkRectNode {
    int pad;
    struct PageLinkRectNode *next;
};
struct PageLinkRectList {
    struct PageLinkRectNode *head;
    struct PageLinkRectNode *tail;
};
struct PageLinkRectState {
    int pad[11];
    struct PageLinkRectNode *head;
    struct PageLinkRectNode *tail;
};
extern struct PageLinkRectList g_gtmenu_page_link_rects;
extern struct PageLinkRectState g_gtmenu_page_parse_flags;

void append_page_link_rect(struct PageLinkRectNode *node)
{
    if (g_gtmenu_page_link_rects.tail != 0) {
        g_gtmenu_page_parse_flags.tail->next = node;
        g_gtmenu_page_link_rects.tail = node;
    } else {
        g_gtmenu_page_link_rects.tail = node;
        g_gtmenu_page_link_rects.head = node;
    }
}
