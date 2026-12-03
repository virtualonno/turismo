#include "page_background.h"
#include "page_node.h"
#include "gtmenu_internal.h"

void set_page_background_color(int color)
{
    PageNode *node;
    PageImage *image;

    node = new_page_node();
    image = alloc_page_data(sizeof(PageImage));
    node->data.image = image;
    image->type = PAGE_NODE_IMAGE;
    node->data.image->flags = PAGE_IMAGE_BACKGROUND | PAGE_IMAGE_SOLID;
    node->data.image->color = color;
    node->data.image->name[0] = 0;
    node->next = 0;
    g_gtmenu_page_pending_bg_node = node;
}


void append_page_box(int list, int flags, int h, int w)
{
    PageNode *node;
    PageBox *box;

    node = new_page_node();
    box = alloc_page_data(sizeof(PageBox));
    node->data.box = box;
    box->type = PAGE_NODE_BOX;
    node->data.box->flags = flags;
    node->data.box->w = w;
    node->data.box->h = h;
    node->next = 0;
    append_page_node(list, (int)node);
}
