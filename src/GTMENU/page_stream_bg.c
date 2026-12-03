#include "gt_crt.h"
#include "heap.h"
#include "link_area.h"
#include "page_background.h"
#include "page_node.h"
#include "page_screen.h"
#include "read_u24.h"
#include "gtmenu_internal.h"

/* Reads a 16-bit value stored low byte first from page data. */

unsigned char *read_s16_le(unsigned char *p, short *value)
{
    union {
        unsigned char bytes[2];
        short value;
    } u;

    u.bytes[0] = *p++;
    u.bytes[1] = *p++;
    *value = u.value;
    return p;
}

void append_link_area(char *href, int shape, const LinkAreaCoords *coords)
{
    struct LinkArea *area;

    area = heap_alloc(sizeof(struct LinkArea));
    area->next = 0;
    crt_strcpy(area->href, href);
    area->shape = shape;
    area->coords = *coords;
    link_area_append_node((struct LinkAreaGroup *)g_gtmenu_link_group_tail, area);
}

unsigned char *read_u24_le(unsigned char *src, int *value)
{
    unsigned char low, mid;
    int lo16;

    low = *src;
    *value = low;
    src++;
    mid = *src;
    src++;
    lo16 = (mid << 8) | low;
    *value = lo16;
    *value = (*src << 16) | lo16;
    return src + 1;
}

typedef struct {
    PageNode *node;
} PendingBgSlot;

extern struct {
    int img_pos;
    int clut_pos;
} g_gtmenu_bg_img_vram_pos;

void set_page_background_image(PageNode **list, char *name)
{
    PageNode *node;

    node = new_page_node();
    node->data.image = alloc_page_data(sizeof(PageImage));
    node->data.image->type = PAGE_NODE_IMAGE;
    crt_strcpy(node->data.image->name, name);
    node->data.image->flags = image_ext_flags(name) | PAGE_IMAGE_BACKGROUND;
    node->data.image->size.dim.w = g_gtmenu_page_screen_cfg.w;
    node->data.image->size.dim.h = g_gtmenu_page_screen_cfg.h;
    node->next = 0;
    if ((node->data.image->flags & 0x00100000U) != 0) {
        append_page_node(list, node);
        ((PendingBgSlot *)&g_gtmenu_page_pending_bg_node)->node = 0;
        node->data.image->size.dim.h = 480;
    } else if ((node->data.image->flags & 0x00010000U) != 0) {
        heap_free(node->data.raw);
        heap_free(node);
        load_background_image((int)name, g_gtmenu_bg_img_vram_pos.clut_pos, g_gtmenu_bg_img_vram_pos.img_pos);
        g_gtmenu_page_pending_bg_node = 0;
    } else {
        g_gtmenu_page_pending_bg_node = node;
    }
}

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

void append_page_box(PageNode **list, int flags, int h, int w)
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
    append_page_node(list, node);
}

void append_page_image(PageNode **list, int align, char *name, char *tag)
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
    append_page_node(list, node);
}
