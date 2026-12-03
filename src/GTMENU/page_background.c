#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "gt_crt.h"
#include "gt_render.h"
#include "page_layout_types.h"
#include "tim_block.h"
#include "gtmenu_internal.h"

/* The page background texture: uploads a TIM to VRAM and draws it as SPRT tiles. */
typedef struct {
    union {
        struct {
            unsigned short clut;
            unsigned short tpage;
        } s;
        struct {
            unsigned int pad : 16;
            unsigned int tx : 4;
            unsigned int ty : 1;
            unsigned int hi : 11;
        } bf;
        struct {
            unsigned int clut_x : 6;
            unsigned int clut_y : 9;
            unsigned int clut_pad : 1;
            unsigned int tp_x : 4;
            unsigned int tp_y : 1;
            unsigned int abr : 2;
            unsigned int tp : 2;
            unsigned int tp_pad : 7;
        } b;
    } u;
    unsigned int mode;
    short x;
    short y;
    short w;
    short h;
    int tail_padding;
} BackgroundTexture;

extern BackgroundTexture g_gtmenu_bg_tex_state;
int upload_tim_block(TimBlock *block, int xy, int wh);

void draw_background_sprite(void *ot, int tpage, unsigned int xy, unsigned int wh)
{
    int ty;
    int tx;
    SprtPrim *sp;
    TpagePrim *tp;

    ty = (tpage & 0x10) << 4;
    tx = (tpage & 0x0f) << 6;
    sp = (SprtPrim *)g_gpu_pkt_ptr;
    {
        unsigned int link = (unsigned int)sp << 8;
        unsigned int ot_next;
        g_gpu_pkt_ptr = (unsigned char *)(sp + 1);
        LWL_OFF(ot_next, ot, 2);
        SWL_OFF(link, ot, 2);
        SWL_OFF(ot_next, sp, 2);
    }
    sp->len = 4;
    sp->code = 0x647f7f7fU;
    sp->x0 = xy;
    sp->y0 = xy >> 16;
    sp->u = (tx & 0x3f) << (2 - (g_gtmenu_bg_tex_state.mode & 7));
    sp->v = ty;
    sp->clut = g_gtmenu_bg_tex_state.u.s.clut;
    sp->w = wh;
    sp->h = wh >> 16;

    tp = (TpagePrim *)g_gpu_pkt_ptr;
    {
        unsigned int link = (unsigned int)tp << 8;
        unsigned int ot_next;
        g_gpu_pkt_ptr = (unsigned char *)(tp + 1);
        LWL_OFF(ot_next, ot, 2);
        SWL_OFF(link, ot, 2);
        SWL_OFF(ot_next, tp, 2);
    }
    tp->len = 1;
    g_gtmenu_bg_tex_state.u.bf.tx = tx >> 6;
    g_gtmenu_bg_tex_state.u.bf.ty = (ty != 0);
    tp->code = g_gtmenu_bg_tex_state.u.s.tpage | 0xe1000000U;
}

void load_background_tim(int *tim, unsigned int clut_xy, unsigned int img_xy)
{
    TimBlock *img;

    crt_memset(&g_gtmenu_bg_tex_state, 0, sizeof(g_gtmenu_bg_tex_state));
    g_gtmenu_bg_tex_state.mode = tim[1];
    if ((tim[1] & 8) == 0) {
        img = (TimBlock *)(tim + 2);
        upload_tim_block(img, img_xy, -1);
        g_gtmenu_bg_tex_state.y = img_xy >> 16;
        g_gtmenu_bg_tex_state.x = img_xy;
        g_gtmenu_bg_tex_state.w = img->w << (2 - (tim[1] & 7));
        g_gtmenu_bg_tex_state.h = img->h;
    } else {
        int *blk = tim + 2;
        img = (TimBlock *)((char *)blk + tim[2]);
        upload_tim_block((TimBlock *)blk, clut_xy, -1);
        upload_tim_block(img, img_xy, -1);
        g_gtmenu_bg_tex_state.x = img_xy;
        g_gtmenu_bg_tex_state.y = img_xy >> 16;
        g_gtmenu_bg_tex_state.w = img->w << (2 - (tim[1] & 7));
        g_gtmenu_bg_tex_state.h = img->h;
        g_gtmenu_bg_tex_state.u.b.clut_x = clut_xy >> 4;
        g_gtmenu_bg_tex_state.u.b.clut_y = clut_xy >> 16;
        g_gtmenu_bg_tex_state.u.b.tp_x = img_xy >> 6;
        g_gtmenu_bg_tex_state.u.b.tp_y = (unsigned short)(img_xy >> 16) >> 8;
        g_gtmenu_bg_tex_state.u.b.abr = 1;
        g_gtmenu_bg_tex_state.u.b.tp = tim[1] & 3;
    }
}

/* Sets the background drawer's state byte and clears its flag. */

typedef struct MenuBgFadeState {
    signed char state;
    signed char flag;
    short timer;
} MenuBgFadeState;
extern MenuBgFadeState g_gtmenu_bg_fade_state;

void set_background_state(char state)
{
    g_gtmenu_bg_fade_state.flag = 0;
    g_gtmenu_bg_fade_state.state = state;
}

/* Unpacks one archive entry into a stack buffer and loads it into a VRAM rectangle. */

void load_archive_image(int archive, int index, int x, int y, int w, int h)
{
    RECT r;
    u_long buf[0x2000];

    decompress_archive_entry(archive, index, buf, sizeof buf);
    r.x = x;
    r.y = y;
    r.w = w;
    r.h = h;
    LoadImage(&r, buf);
    DrawSync(0);
}
