#include "gt_render.h"
#include "heap.h"
#include "tim_block.h"
#include "page_draw.h"
#include "page_layout_types.h"

typedef struct {
    unsigned short img_x;
    unsigned short img_y;
    unsigned short clut_x;
    unsigned short clut_y;
    int max_h;
} VramAlloc;

extern VramAlloc g_gtmenu_inline_img_vram_alloc;
extern PageLayout g_gtmenu_page_layout;

void add_page_link_rect();
int upload_tim_block(TimBlock *block, int xy, int wh);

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
        sp = (SprtPrim *)g_gtmenu_pkt_ptr;
        g_gtmenu_pkt_ptr = (unsigned int *)(sp + 1);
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
        r.x = sp->x = g_gtmenu_page_layout.cur.x;
        ret.y = g_gtmenu_page_layout.cur.y;
        r.y = sp->y = g_gtmenu_page_layout.cur.y;
        r.w = sp->w = node->w;
        r.h = sp->h = node->h;
        sp->u = g_gtmenu_page_layout.tex.tu;
        sp->v = g_gtmenu_page_layout.tex.tv;
        sp->clut = g_gtmenu_page_layout.tex.u.r.clut;

        tp = (TpagePrim *)g_gtmenu_pkt_ptr;
        g_gtmenu_pkt_ptr = (unsigned int *)(tp + 1);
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
        add_page_link_rect(r, g_gtmenu_page_layout.f6C);
    }
    g_gtmenu_page_layout.flags |= (unsigned short)node->flags;
    g_gtmenu_page_layout.f78 = (g_gtmenu_page_layout.cur.x += r.w);
    g_gtmenu_page_layout.f7A = r.y + r.h;
    heap_free(buf);
    return ret;
}
