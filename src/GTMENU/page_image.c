#include "page_node.h"
#include "gt_crt.h"
#include "gtmenu_internal.h"


void append_page_image(int list, int align, char *name, char *tag)
{
    PageNode *node;

    node = new_page_node();
    node->data.image = alloc_page_data(sizeof(PageImage));
    node->data.image->type = PAGE_NODE_IMAGE;
    crt_strcpy(node->data.image->name, name);
    crt_strcpy(node->data.image->tag, tag);
    node->data.image->flags = image_ext_flags(name) | align;
    node->data.image->size.word = 0;
    node->next = 0;
    append_page_node(list, (int)node);
}
