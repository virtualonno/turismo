#include "heap.h"
#include "tim_block.h"
#include "page_layout_types.h"

extern PageLayout g_gtmenu_page_layout;

int upload_tim_block(void *block, int xy, int limit);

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

    img_xy = upload_tim_block(blk, img_xy, -1);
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
