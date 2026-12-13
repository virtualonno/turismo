#include "gt_crt.h"
#include "heap.h"
#include "link_area.h"
#include "page_background.h"
#include "page_node.h"
#include "page_screen.h"
#include "read_u24.h"
#include "gtmenu_internal.h"
#include "page_break.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "gt_render.h"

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

void append_page_spaced_break(PageNode **list, int flags)
{
    PageNode *node;

    node = new_page_node();
    node->data.brk = alloc_page_data(sizeof(PageBreak));
    node->data.brk->type = PAGE_NODE_SPACED_BREAK;
    node->data.brk->flags = flags;
    node->next = 0;
    if ((g_gtmenu_page_parse_flags.flags & PAGE_PARSE_IN_CELL) != 0) {
        append_page_node((PageNode **)&g_gtmenu_page_parse_flags.cell->head, node);
    } else {
        append_page_node(list, node);
    }
}

extern PageParseState g_gtmenu_page_parse_flags;

void begin_page_table(short border, short cellpad, short cellspace, short value)
{
    PageNode *node;
    PageParseState *state;

    node = new_page_node();
    node->data.table = alloc_page_data(PAGE_TABLE_BYTES);
    crt_memset(node->data.raw, 0, PAGE_TABLE_BYTES);
    node->data.table->type = PAGE_NODE_TABLE;
    node->data.table->flags = 0;
    state = &g_gtmenu_page_parse_flags;
    if ((state->flags & 0x800) != 0) {
        node->data.table->flags |= 0x800;
        state->flags &= ~0x800U;
    }
    node->data.table->border = border;
    node->data.table->cellpad = cellpad;
    node->data.table->cellspace = cellspace;
    node->data.table->attr_width = value;
    node->next = 0;
    g_gtmenu_page_parse_flags.table = node;
}

/* Links a cell to the end of the current table's cell list. */

void append_page_cell(PageCell *cell)
{
    if (g_gtmenu_page_parse_flags.table->data.table->tail != 0) {
        g_gtmenu_page_parse_flags.table->data.table->tail->next = cell;
        g_gtmenu_page_parse_flags.table->data.table->tail = cell;
    } else {
        PageTable *table = g_gtmenu_page_parse_flags.table->data.table;
        table->tail = cell;
        table->head = cell;
    }
}

/* Allocates a zeroed table cell with an empty node list. */

PageCell *new_page_cell(void)
{
    PageCell *cell = heap_alloc(sizeof(PageCell));

    crt_memset(cell, 0, sizeof(PageCell));
    cell->tail = 0;
    cell->head = 0;
    return cell;
}

/* Reads a table cell's attributes from page data and makes it the current cell. */

unsigned char *read_s16_le(unsigned char *p, short *value);

unsigned char *read_page_cell(unsigned char *p, PageCell *cell)
{
    unsigned char flags = *p++;

    if (flags & 1) {
        unsigned char c = *p++;
        if (c == 0 || c == 3) {
            cell->flags |= 2;
        } else if (c == 1) {
            cell->flags |= 1;
        } else if (c == 5) {
            cell->flags |= 4;
        }
    }
    if (flags & 2) {
        p = read_s16_le(p, &cell->f0C);
    }
    if (flags & 4) {
        cell->flags |= 0x100;
    }
    if (flags & 8) {
        p = read_s16_le(p, &cell->f0E);
    }
    if (flags & 0x10) {
        unsigned char c = *p++;
        if (c == 0 || c == 2) {
            cell->flags |= 0x20;
        } else if (c == 4) {
            cell->flags |= 8;
        } else if (c == 6) {
            cell->flags |= 0x10;
        }
    }
    if (flags & 0x20) {
        p = read_s16_le(p, &cell->f10);
    }
    if (flags & 0x40) {
        p = read_u24_le(p, (int *)&cell->bg_color);
        cell->flags |= PAGE_CELL_BG_COLOR;
    }
    g_gtmenu_page_cell_cursor.cell = cell;
    g_gtmenu_page_cell_cursor.row_cells++;
    if (g_gtmenu_page_cell_cursor.rows == 0) {
        g_gtmenu_page_cell_cursor.rows++;
    }
    return p;
}

/* Adds a named, empty link area group to the page's group list. */

void add_link_area_group(char *name)
{
    struct LinkAreaGroup *group = heap_alloc(sizeof(struct LinkAreaGroup));

    crt_strcpy(group->name, name);
    group->next = 0;
    group->head = 0;
    group->tail = 0;
    group->origin = 0;
    append_link_area_group(group);
}

/* Reads a string length from page data: one byte, or when its top bit is set
   fifteen bits over two bytes, high byte first. */

unsigned char *read_length(unsigned char *src, unsigned short *len)
{
    unsigned int b = *src++;

    *len = b;
    if (b & 0x80) {
        unsigned int lo = *src++;
        *len = lo | ((b << 8) & 0x7f00);
    }
    return src;
}

/* Allocates a zeroed page node. */

PageNode *new_page_node(void)
{
    PageNode *node;

    node = heap_alloc(sizeof(PageNode));
    crt_memset(node, 0, sizeof(PageNode));
    return node;
}

/* Allocates a page node's data record. */

void *alloc_page_data(int size)
{
    return heap_alloc(size);
}

/* Frees a table's cells and every node in them; the table record is its caller's. */

void free_page_table(PageTable *table)
{
    PageCell *cell = table->head;

    while (cell != 0) {
        PageNode *node = cell->head;
        PageCell *next = cell->next;
        while (node != 0) {
            PageNode *cur = node;
            node = node->next;
            free_page_node(cur);
        }
        heap_free(cell);
        cell = next;
    }
}

/* Find the menu page's link under a point: rect links first, then each link
   area group's areas. Returns the link's href, or null. */
struct LinkRect {
    int before_next_padding;
    struct LinkRect *next;
    char href[32];
    RECT rect;
};
int rect_contains_point(RECT r, short px, short py);

void *page_link_hit_test(int x, int y)
{
    struct LinkRect *link = (struct LinkRect *)g_gtmenu_page_link_rects.head;
    struct LinkAreaGroup *group;
    struct LinkArea *found;

    while (link != 0) {
        if (rect_contains_point(link->rect, (short)x, (short)y) != 0) {
            break;
        }
        link = link->next;
    }
    if (link != 0) {
        return link->href;
    }
    group = g_gtmenu_link_group_list.head;
    found = 0;
    while (group != 0 && found == 0) {
        struct LinkArea *area = group->head;
        while (area != 0 && found == 0) {
            if (link_area_hit(area, group->origin, (short)x, (short)y) != 0) {
                found = area;
            }
            area = area->next;
        }
        group = group->next;
    }
    if (found != 0) {
        return found->href;
    }
    return 0;
}

void cursor_save_bg(void *ot, int x, int y, int field)
{
    DrMovePrim *q;

    if (field < 0) {
        DrMovePrim *p = (DrMovePrim *)g_gpu_pkt_ptr;
        unsigned int prev_prim, sh;
        g_gpu_pkt_ptr = (unsigned char *)(p + 1);
        sh = (unsigned int)p << 8;
        LWL_OFF(prev_prim, ot, 2);
        SWL_OFF(sh, ot, 2);
        SWL_OFF(prev_prim, p, 2);
        p->len = 4;
        q = p;
        q->code = 0x80000000U;
        q->x0 = x;
        q->y0 = y;
        q->x1 = g_gtmenu_cursor_backup_tex.uv[0];
        q->y1 = g_gtmenu_cursor_backup_tex.clut[0];
        q->w = 32;
        q->h = 32;
    } else {
        int i;

        for (i = 0; i < 34; i += 2) {
            DrMovePrim *p = (DrMovePrim *)g_gpu_pkt_ptr;
            unsigned int prev_prim, sh;
            g_gpu_pkt_ptr = (unsigned char *)(p + 1);
            sh = (unsigned int)p << 8;
            LWL_OFF(prev_prim, ot, 2);
            SWL_OFF(sh, ot, 2);
            SWL_OFF(prev_prim, p, 2);
            p->len = 4;
            q = p;
            q->code = 0x80000000U;
            q->x0 = x;
            q->y0 = (y & -2) + i + field;
            q->x1 = g_gtmenu_cursor_backup_tex.uv[field];
            q->y1 = g_gtmenu_cursor_backup_tex.clut[field] + i + field;
            q->w = 32;
            q->h = 1;
        }
    }
}

extern unsigned short g_gtmenu_cursor_backup_y[2];

void cursor_restore_bg(unsigned int *ot, int x, int y, int field)
{
    DrMovePrim *q;

    if (field < 0) {
        DrMovePrim *p = (DrMovePrim *)g_gpu_pkt_ptr;
        unsigned short src_y;
        unsigned int ot_next, sh;

        g_gpu_pkt_ptr = (unsigned char *)(p + 1);
        sh = (unsigned int)p << 8;
        LWL_OFF(ot_next, ot, 2);
        SWL_OFF(sh, ot, 2);
        SWL_OFF(ot_next, p, 2);
        p->len = 4;
        q = p;
        q->code = 0x80000000U;
        q->x0 = g_gtmenu_cursor_backup_tex.uv[0];
        src_y = g_gtmenu_cursor_backup_tex.clut[0];
        q->x1 = x;
        q->y1 = y;
        q->w = 32;
        q->h = 32;
        q->y0 = src_y;
    } else {
        int i;

        for (i = 0; i < 34; i += 2) {
            DrMovePrim *p = (DrMovePrim *)g_gpu_pkt_ptr;
            unsigned short src_y;
            unsigned int ot_next, sh;

            g_gpu_pkt_ptr = (unsigned char *)(p + 1);
            sh = (unsigned int)p << 8;
            LWL_OFF(ot_next, ot, 2);
            SWL_OFF(sh, ot, 2);
            SWL_OFF(ot_next, p, 2);
            p->len = 4;
            q = p;
            q->code = 0x80000000U;
            q->x0 = g_gtmenu_cursor_backup_tex.uv[field];
            src_y = g_gtmenu_cursor_backup_y[field];
            q->x1 = x;
            q->y1 = (y & -2) + i + field;
            q->w = 32;
            q->h = 1;
            q->y0 = src_y + i + field;
        }
    }
}
