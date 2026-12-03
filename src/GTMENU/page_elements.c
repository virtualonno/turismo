#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libpress.h>
#include <strings.h>
#include "gt_crt.h"
#include "gt_render.h"
#include "heap.h"
#include "link_area.h"
#include "page_draw.h"
#include "page_layout_types.h"
#include "page_node.h"
#include "screen_rect.h"
#include "tim_block.h"
#include "gtmenu_internal.h"

extern MenuPageCursorState g_gtmenu_page_cursor_state;

int page_align_x(int w)
{
    int res;
    if (g_gtmenu_page_cursor_state.flags & 1) {
        if (w < g_gtmenu_page_cursor_state.font.right - g_gtmenu_page_cursor_state.font.left) {
            res = (g_gtmenu_page_cursor_state.font.left + g_gtmenu_page_cursor_state.font.right - w) / 2;
        } else {
            res = g_gtmenu_page_line_margins[0];
        }
    } else {
        if (g_gtmenu_page_cursor_state.cur_x < g_gtmenu_page_cursor_state.font.right) {
            res = g_gtmenu_page_cursor_state.cur_x;
        } else {
            res = g_gtmenu_page_line_margins[0];
        }
    }
    return res;
}

void draw_cached_glyph(unsigned short code, P_TAG *ot, unsigned int xy, unsigned int size, int mode);

void draw_outlined_glyph(unsigned short code, void *ot, unsigned int size, int blend)
{
    short x = g_gtmenu_page_cursor_state.cur_x + 1;
    short y = g_gtmenu_page_cursor_state.cur_y + 1;

    if (g_gtmenu_page_cursor_state.flags & 0x10000) {
        blend = 0;
    }

    draw_cached_glyph(code, ot, (x & 0xffff) | ((unsigned int)y << 16), size, 0);
    draw_cached_glyph(code, ot, (x & 0xffff) | ((unsigned int)(y - 1) << 16), size, blend);
    draw_cached_glyph(code, ot, (x & 0xffff) | ((unsigned int)(y + 1) << 16), size, blend);
    draw_cached_glyph(code, ot, ((x - 1) & 0xffff) | ((unsigned int)y << 16), size, blend);
    draw_cached_glyph(code, ot, ((x + 1) & 0xffff) | ((unsigned int)y << 16), size, blend);
}

extern PageBounds g_gtmenu_page_default_bounds;

void end_image_wrap(void)
{
    if (g_gtmenu_page_cursor_state.cur_y >= g_gtmenu_page_cursor_state.f72) {
        if (g_gtmenu_page_cursor_state.flags & 0xc0) {
            g_gtmenu_page_cursor_state.flags &= ~0xc0;
            g_gtmenu_page_cursor_state.font.left = g_gtmenu_page_default_bounds.left;
            g_gtmenu_page_cursor_state.font.right = g_gtmenu_page_default_bounds.right;
        }
    }
}

void draw_link_underline(void *ot, PageLinkUnderlineRect r)
{
    GpuLineF2 *p1 = g_gpu_pkt_ptr;
    unsigned int col = g_gtmenu_page_cur_text_color;
    GpuLineF2 *p2;

    g_gpu_pkt_ptr = p1 + 1;
    {
        unsigned int ot_next;
        unsigned int sh = (unsigned int)p1 << 8;
        __asm__ volatile ("lwl %0, 2(%1)" : "=r"(ot_next) : "r"(ot));
        __asm__ volatile ("swl %0, 2(%1)" : : "r"(sh), "r"(ot) : "memory");
        __asm__ volatile ("swl %0, 2(%1)" : : "r"(ot_next), "r"(p1) : "memory");
    }
    p1->len = 3;
    p1->color = col | 0x40000000U;
    p1->x0 = r.x + 1;
    p1->y0 = r.y + r.h - 2;
    p1->x1 = r.x + r.w - 2;
    p1->y1 = r.y + r.h - 2;

    p2 = g_gpu_pkt_ptr;
    g_gpu_pkt_ptr = p2 + 1;
    {
        unsigned int sh = (unsigned int)p2 << 8;
        unsigned int ot_next;
        __asm__ volatile ("lwl %0, 2(%1)" : "=r"(ot_next) : "r"(ot));
        __asm__ volatile ("swl %0, 2(%1)" : : "r"(sh), "r"(ot) : "memory");
        __asm__ volatile ("swl %0, 2(%1)" : : "r"(ot_next), "r"(p2) : "memory");
    }
    p2->len = 3;
    p2->color = col | 0x62000000U;
    p2->x0 = r.x;
    p2->y0 = r.y + r.h - 3;
    p2->x1 = r.w;
    p2->y1 = 3;
}

struct PageLinkRectEntry {
    int f0;
    int f4;
    char name[32];
    struct PageLinkRectBounds r;
};

void add_page_link_rect(struct PageLinkRectBounds r, struct PageLinkSource *link_src)
{
    struct PageLinkRectEntry *n;

    r.y--;
    n = alloc_page_link_rect();
    n->r = r;
    crt_strcpy(n->name, link_src->base + 12);
    n->f4 = 0;
    append_page_link_rect(n);
}

static int count_page_link_rects(void)
{
    struct PageLinkRectNode *p = g_gtmenu_page_link_rects.head;
    int n = 0;

    while (p != 0) {
        p = p->next;
        n++;
    }
    return n;
}

/* Counts the link areas of every link area group. */

static int count_link_areas_gtmenu(void)
{
    struct LinkAreaGroup *group;
    struct LinkArea *area;
    int count;

    count = 0;
    for (group = g_gtmenu_link_group_list.head; group != 0; group = group->next) {
        for (area = group->head; area != 0; area = area->next) {
            ++count;
        }
    }
    return count;
}

/* MDEC still-image loader and input-done callback for menu screens. */

void mdec_in_done_cb(void)
{
    DecDCTinCallback(0);
    DecDCToutSync(0);
}

int load_mdec_image(void *path, RECT *rect)
{
    RECT r1;
    RECT r2;
    void *file_buf;
    void *vlc_buf;
    unsigned char *img_buf;
    int img_words;
    int end_x;
    unsigned char *p;

    r2.x = rect->x;
    r2.y = rect->y;
    r2.w = 16;
    r2.h = rect->h;
    r1 = r2;
    if (rect->w < 16) {
        rect->w = 16;
        r1.w = 16;
    }
    if (rect->h < 256) {
        rect->h = 256;
        r1.h = 256;
    }
    file_buf = menu_img_load(path);
    if (file_buf == 0) {
        return 1;
    }
    vlc_buf = heap_alloc(DecDCTBufSize(file_buf) * 4 + 256);
    if (vlc_buf == 0) {
        heap_free(file_buf);
        return 2;
    }
    img_words = (rect->w * rect->h) / 2;
    img_buf = (unsigned char *)heap_alloc(img_words * 4);
    if (img_buf == 0) {
        heap_free(vlc_buf);
        heap_free(file_buf);
        return 3;
    }
    DecDCTinCallback(mdec_in_done_cb);
    mdec_vlc_decode(file_buf, vlc_buf);
    DecDCTReset(1);
    DecDCTin(vlc_buf, 0);
    heap_free(file_buf);
    DecDCTout(img_buf, img_words);
    DecDCToutSync(0);
    end_x = rect->x + rect->w;
    p = img_buf;
    while (r1.x < end_x) {
        LoadImage(&r1, p);
        r1.x += 16;
        p += rect->h * 32;
    }
    DrawSync(0);
    heap_free(img_buf);
    heap_free(vlc_buf);
    return 0;
}

int find_link_area_group(int group_name)
{
    int group;
    int v2;

    group = (int)g_gtmenu_link_group_list.head;
    if (group != 0) {
        v2 = group + 8;
        for (;;) {
            if (strcmp(v2, group_name) != 0) {
                group = *(int *)group;
                v2 = group + 8;
                if (group != 0) {
                    continue;
                }
            }
            break;
        }
    }
    return group;
}

void draw_page_rect(unsigned int *ot, unsigned int color, PageRect r)
{
    unsigned int *p = g_gpu_pkt_ptr;
    unsigned int link = (unsigned int)p << 8;
    unsigned int ot_next;

    g_gpu_pkt_ptr = p + 4;
    LWL_OFF(ot_next, ot, 2);
    SWL_OFF(link, ot, 2);
    SWL_OFF(ot_next, p, 2);
    ((unsigned char *)p)[3] = 3;
    p[1] = color | 0x60000000;
    ((unsigned short *)p)[4] = r.x;
    ((unsigned short *)p)[5] = r.y;
    ((unsigned short *)p)[6] = r.w;
    ((unsigned short *)p)[7] = r.h;
}

extern PageLayout g_gtmenu_page_layout;

int upload_tim_block(TimBlock *block, int xy, int wh);

PageCursorPoint load_page_tim_tex(ImgNode *node, int clut_xy, int img_xy)
{
    void *buf;
    int *tim;
    int *blk;
    short img_y;
    PageCursorPoint dim;

    buf = (void *)menu_img_load(node->name);
    blk = buf;
    if (blk == 0) {
        PageCursorPoint zero = { 0, 0 };
        return zero;
    }
    tim = ++blk;
    blk = tim + 1;
    if (*tim & 8) {
        clut_xy = upload_tim_block((TimBlock *)blk, clut_xy, -1);
        blk = (int *)((char *)blk + tim[1]);
    }

    {
        unsigned short w = ((TimBlock *)blk)->w << (2 - (*tim & 7));
        unsigned short h;
        dim.x = w;
        node->w = w;
        h = ((TimBlock *)blk)->h;
        dim.y = h;
        node->h = h;
    }

    img_xy = upload_tim_block((TimBlock *)blk, img_xy, -1);
    g_gtmenu_page_layout.tex.u.r.clut = (g_gtmenu_page_layout.tex.u.r.tpage = 0);
    g_gtmenu_page_layout.tex.u.b.clut_x = clut_xy & 0x3f;
    g_gtmenu_page_layout.tex.u.b.clut_y = clut_xy >> 16;
    g_gtmenu_page_layout.tex.u.b.tp_x = (unsigned int)img_xy >> 6;
    img_y = img_xy >> 16;
    g_gtmenu_page_layout.tex.u.b.tp_y = img_y >> 8;
    g_gtmenu_page_layout.tex.u.b.abr = 1;
    g_gtmenu_page_layout.tex.u.b.tp = *tim & 3;
    g_gtmenu_page_layout.tex.tu = (img_xy & 0x3f) << (2 - (*tim & 7));
    g_gtmenu_page_layout.tex.tv = img_y & 0xff;
    heap_free(buf);
    return dim;
}

typedef struct {
    unsigned short img_x;
    unsigned short img_y;
    unsigned short clut_x;
    unsigned short clut_y;
    int max_h;
} VramAlloc;

extern VramAlloc g_gtmenu_inline_img_vram_alloc;


static PageCursorPoint draw_page_tim_image(void *ot, ImgNode *node)
{
    int avail_w = g_gtmenu_page_layout.font.right - g_gtmenu_page_layout.font.left;
    void *buf;
    int max_h = g_gtmenu_inline_img_vram_alloc.max_h;
    int clut_xy = g_gtmenu_inline_img_vram_alloc.clut_x | (g_gtmenu_inline_img_vram_alloc.clut_y << 16);
    int img_xy = g_gtmenu_inline_img_vram_alloc.img_x | (g_gtmenu_inline_img_vram_alloc.img_y << 16);
    int *tim;
    int *blk;
    TimBlock *p;
    TimBlock tb;
    PageCursorPoint ret;
    PageRect r;
    PageCursorPoint dim;

    buf = (void *)menu_img_load(node->name);
    blk = (int *)buf;
    if (blk == 0) {
        { PageCursorPoint z = { 0, 0 }; return z; }
    }
    tim = ++blk;
    blk = tim + 1;

    if (*tim & 8) {
        clut_xy = upload_tim_block(blk, clut_xy, -1);
        blk = (int *)((char *)blk + tim[1]);
    }

    {
        unsigned short w = ((TimBlock *)blk)->w << (2 - (*tim & 7));
        unsigned short h;
        dim.x = w;
        node->w = w;
        h = ((TimBlock *)blk)->h;
        dim.y = h;
        node->h = h;
    }

    p = (TimBlock *)blk;
    if (g_gtmenu_page_layout.flags & 1) {
        if ((int)dim.x >= avail_w) {
            g_gtmenu_page_layout.cur.x = g_gtmenu_page_layout.font.left;
        } else {
            g_gtmenu_page_layout.cur.x = (avail_w - (int)dim.x) / 2;
        }
    }
    if (node->flags & 0x40) {
        g_gtmenu_page_layout.cur.x = (g_gtmenu_page_layout.font.right -= node->w);
    }
    if ((int)dim.y >= max_h) {
        tb.x = p->x;
        tb.y = p->y;
        tb.w = p->w;
        tb.h = max_h;
        tb.bnum = tb.w * tb.h + 12;
    } else {
        SprtPrim *sp;
        TpagePrim *tp;
        short img_y;

        img_xy = upload_tim_block(p, img_xy, -1);
        g_gtmenu_page_layout.tex.u.r.clut = (g_gtmenu_page_layout.tex.u.r.tpage = 0);
        g_gtmenu_page_layout.tex.u.b.clut_x = clut_xy & 0x3f;
        g_gtmenu_page_layout.tex.u.b.clut_y = clut_xy >> 16;
        g_gtmenu_page_layout.tex.u.b.tp_x = (unsigned int)img_xy >> 6;
        img_y = img_xy >> 16;
        g_gtmenu_page_layout.tex.u.b.tp_y = img_y >> 8;
        g_gtmenu_page_layout.tex.u.b.abr = 1;
        g_gtmenu_page_layout.tex.u.b.tp = *tim & 3;
        sp = (SprtPrim *)g_gpu_pkt_ptr;
        g_gpu_pkt_ptr = (unsigned int *)(sp + 1);
        g_gtmenu_page_layout.tex.tu = (img_xy & 0x3f) << (2 - (*tim & 7));
        g_gtmenu_page_layout.tex.tv = img_y & 0xff;
        {
            unsigned int link = (unsigned int)sp << 8;
            unsigned int ot_next;
            LWL_OFF(ot_next, ot, 2);
            SWL_OFF(link, ot, 2);
            SWL_OFF(ot_next, sp, 2);
        }
        sp->len = 4;
        sp->code = 0x64808080;
        ret.x = g_gtmenu_page_layout.cur.x;
        r.x = sp->x0 = g_gtmenu_page_layout.cur.x;
        ret.y = g_gtmenu_page_layout.cur.y;
        r.y = sp->y0 = g_gtmenu_page_layout.cur.y;
        r.w = sp->w = node->w;
        r.h = sp->h = node->h;
        sp->u = g_gtmenu_page_layout.tex.tu;
        sp->v = g_gtmenu_page_layout.tex.tv;
        sp->clut = g_gtmenu_page_layout.tex.u.r.clut;

        tp = (TpagePrim *)g_gpu_pkt_ptr;
        g_gpu_pkt_ptr = (unsigned int *)(tp + 1);
        {
            unsigned int link = (unsigned int)tp << 8;
            unsigned int ot_next;
            LWL_OFF(ot_next, ot, 2);
            SWL_OFF(link, ot, 2);
            SWL_OFF(ot_next, tp, 2);
        }
        tp->len = 1;
        tp->code = g_gtmenu_page_layout.tex.u.r.tpage | 0xe1000200;
    }
    if (g_gtmenu_page_layout.flags & 0x100) {
        add_page_link_rect(*(struct PageLinkRectBounds *)&r, (struct PageLinkSource *)g_gtmenu_page_layout.f6C);
    }
    g_gtmenu_page_layout.flags |= (unsigned short)node->flags;
    g_gtmenu_page_layout.f78 = (g_gtmenu_page_layout.cur.x += r.w);
    g_gtmenu_page_layout.f7A = r.y + r.h;
    heap_free(buf);
    return ret;
}

/* Draws a page image whose texture the page state already holds as a sprite at the page
   cursor (at the right margin for flag 0x40), advances the cursor and returns where it drew. */

#define LINK_PRIM(ot, p) { \
    unsigned int _tmp; \
    unsigned int _sh = (unsigned int)(p) << 8; \
    __asm__ volatile ("lwl %0, 2(%1)" : "=r"(_tmp) : "r"(ot)); \
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(_sh), "r"(ot) : "memory"); \
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(_tmp), "r"(p) : "memory"); \
}



PageCursorPoint draw_page_cached_image(void *ot, PageImage *image)
{
    PageCursorPoint pos;
    struct PageLinkRectBounds rect;
    SprtPrim *sprt;
    TpagePrim *tpage;

    if (image->flags & 0x40)
        g_gtmenu_page_cursor_state.cur_x = (g_gtmenu_page_cursor_state.font.right -= image->size.dim.w);

    sprt = (SprtPrim *)g_gpu_pkt_ptr;
    g_gpu_pkt_ptr = (unsigned int *)(sprt + 1);
    LINK_PRIM(ot, sprt);
    sprt->len = 4;
    sprt->code = 0x64808080;
    pos.x = g_gtmenu_page_cursor_state.cur_x;
    rect.x = sprt->x0 = g_gtmenu_page_cursor_state.cur_x;
    pos.y = g_gtmenu_page_cursor_state.cur_y;
    rect.y = sprt->y0 = g_gtmenu_page_cursor_state.cur_y;
    rect.w = sprt->w = image->size.dim.w;
    rect.h = sprt->h = image->size.dim.h;
    sprt->u = g_gtmenu_page_cursor_state.tex.tu;
    sprt->v = g_gtmenu_page_cursor_state.tex.tv;
    sprt->clut = g_gtmenu_page_cursor_state.tex.u.r.clut;

    tpage = (TpagePrim *)g_gpu_pkt_ptr;
    g_gpu_pkt_ptr = (unsigned int *)(tpage + 1);
    LINK_PRIM(ot, tpage);
    tpage->len = 1;
    tpage->code = g_gtmenu_page_cursor_state.tex.u.r.tpage | 0xe1000200;
    if (g_gtmenu_page_cursor_state.flags & 0x100)
        add_page_link_rect(rect, (struct PageLinkSource *)g_gtmenu_page_cursor_state.f64);
    g_gtmenu_page_cursor_state.flags |= (unsigned short)image->flags;
    g_gtmenu_page_cursor_state.f70 = (g_gtmenu_page_cursor_state.cur_x += rect.w);
    g_gtmenu_page_cursor_state.f72 = rect.y + rect.h;
    return pos;
}
#undef LINK_PRIM

TextExtent measure_text_nodes(struct TextNode *list);

void measure_page_table(LayoutTable **table)
{
    LayoutItem *item;
    TextExtent ext;
    TextExtent size;
    int col = 0;
    int row = 0;
    short margin = (*table)->cellpad * 2;
    short pad = (*table)->cellspace;
    short ncols = (*table)->cols;
    short nrows = (*table)->rows;
    short sum;

    for (item = (*table)->items; item != 0; item = item->next) {
        ext = measure_text_nodes(item->text); item->extent = ext; size = ext; size.s.width = margin + size.s.width; size.s.height = margin + size.s.height;
        if ((*table)->sizes[row].row_h < size.s.height) {
            (*table)->sizes[row].row_h = size.s.height;
        }
        if ((*table)->sizes[col].col_w < size.s.width) {
            (*table)->sizes[col].col_w = size.s.width;
        }
        if (++col >= ncols) {
            col = 0;
            row++;
        }
    }
    sum = 0;
    for (col = 0; col < ncols; col++) {
        sum += (*table)->sizes[col].col_w;
    }
    (*table)->w = sum + pad * (ncols + 1) + (*table)->border * 2;
    sum = 0;
    for (row = 0; row < nrows; row++) {
        sum += (*table)->sizes[row].row_h;
    }
    (*table)->h = sum + pad * (nrows + 1) + (*table)->border * 2;
}

unsigned char *draw_convex_poly_f(unsigned int *ot, unsigned int *points, int count, unsigned int color);
void *draw_filled_rect(unsigned int *ot, unsigned int *rect, unsigned int color);

void draw_page_table_borders(void *ot, PageTableBorderLayout **table_p)
{
    PageTableBorderLayout *t = *table_p;
    short x0 = t->cellpad + g_gtmenu_page_layout.saved.x;
    short y0 = t->cellpad + g_gtmenu_page_layout.saved.y;
    short pad = t->cellspace;
    short border = t->border;
    short x1 = x0 + t->w - 1;
    short y1 = y0 + t->h - 1;
    PageCursorPoint quad[4];
    ScreenRect box;
    int i;

    quad[0].x = x0;
    quad[0].y = y0;
    quad[1].x = x1 + border;
    quad[1].y = y0;
    quad[2].y = border + y0;
    quad[2].x = x1;
    quad[3].x = border + x0;
    quad[3].y = quad[2].y;
    draw_convex_poly_f(ot, quad, 4, 0);

    quad[1] = quad[3];
    quad[2].x = quad[3].x;
    quad[2].y = y1;
    quad[3].x = quad[0].x;
    quad[3].y = y1 + border;
    draw_convex_poly_f(ot, quad, 4, 0);

    quad[0] = quad[2];
    quad[1].x = x1;
    quad[1].y = quad[0].y;
    quad[2].x = x1 + border;
    quad[2].y = y1 + border;
    draw_convex_poly_f(ot, quad, 4, 0);

    quad[3] = quad[1];
    quad[0].x = x1;
    quad[0].y = border + y0;
    quad[1].x = x1 + border;
    quad[1].y = y0;
    draw_convex_poly_f(ot, quad, 4, 0);

    box.x0 = border + x0;
    box.y0 = border + y0;
    box.x1 = pad + (border + x0);
    box.y1 = y1;
    for (i = 0; i < (*table_p)->cols; i++) {
        draw_filled_rect(ot, &box, 0);
        box.x0 += pad + (*table_p)->sizes[i].col_w;
        box.x1 = pad + box.x0;
    }
    draw_filled_rect(ot, &box, 0);

    box.x0 = x0 + border;
    box.y0 = y0 + border;
    box.y1 = pad + box.y0;
    box.x1 = x1;
    for (i = 0; i < (*table_p)->rows; i++) {
        draw_filled_rect(ot, &box, 0);
        box.y0 += pad + (*table_p)->sizes[i].row_h;
        box.y1 = pad + box.y0;
    }
    draw_filled_rect(ot, &box, 0);
}

/* Appends a link area to a link area group's list. */

void link_area_append_node(struct LinkAreaGroup *group_addr, struct LinkArea *area_addr)
{
    struct LinkArea *tail;

    tail = group_addr->tail;
    if (tail != 0) {
        tail->next = area_addr;
        group_addr->tail = area_addr;
    } else {
        group_addr->tail = area_addr;
        group_addr->head = area_addr;
    }
}

int image_ext_flags(char *name)
{
    int flags = 0;

    if (strstr(name, ".bs0")) {
        flags = 0x100000;
    } else if (strstr(name, ".bs1")) {
        flags = 0x200000;
    } else if (strstr(name, ".bs2")) {
        flags = 0x400000;
    } else if (strstr(name, ".bs3")) {
        flags = 0x800000;
    } else if (strstr(name, ".slt") && strstr(name, ".f2.")) {
        flags = 0x40000;
    } else if (strstr(name, ".slt")) {
        flags = 0x10000;
    }
    return flags;
}
