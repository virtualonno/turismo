#include "gt_render.h"
#include "gtmain_internal.h"
#include "gte_inline.h"
#include "car_model_render.h"
#include "vector_math.h"

struct CopyPkt {
    unsigned char pad_0[3];
    unsigned char len;
    unsigned int save_cmd;
    unsigned int save_src;
    unsigned int save_dst;
    unsigned int wh0;
    unsigned int move_cmd;
    unsigned int move_src;
    unsigned int move_dst;
    unsigned int wh1;
    unsigned int restore_cmd;
    unsigned int restore_src;
    unsigned int restore_dst;
    unsigned int wh2;
};

void car_emit_clut_swap(unsigned int *ot, unsigned int car_idx, unsigned int scratch_xy)
{
    unsigned int idx = car_idx + 194;
    unsigned int x = (idx & 0x3f) << 4;
    unsigned int xy0 = x & 0xffff;
    unsigned int y = (idx >> 6) << 16;
    unsigned int xy1;
    unsigned int wh;
    struct CopyPkt *p;
    unsigned int link;
    unsigned int ot_next;
    xy0 |= y;
    xy1 = (x + 16) | y;
    wh = 0x00010010;
    p = g_gpu_pkt_ptr;
    p->move_src = xy1;
    p->restore_dst = xy1;
    p->save_cmd = 0x80000000;
    p->move_cmd = 0x80000000;
    p->restore_cmd = 0x80000000;
    p->len = 12;
    p->save_src = xy0;
    p->save_dst = scratch_xy;
    p->move_dst = xy0;
    p->restore_src = scratch_xy;
    p->wh0 = wh;
    p->wh1 = wh;
    link = (unsigned int)p << 8;
    p->wh2 = wh;
    LWL_OFF(ot_next, ot, 2);
    SWL_OFF(link, ot, 2);
    SWL_OFF(ot_next, p, 2);
    g_gpu_pkt_ptr = p + 1;
}

void matrix_mul(void *, void *, void *);

#include "wheel_apply_matrix.inc"

void wheel_world_pos(WheelTransformCtx *ctx, int x, int y, int z)
{
#include "wheel_world_pos.inc"
}
