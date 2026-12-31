#include "../gtmain_internal.h"
#include "graphics/gt_render.h"
#include "hw/gte_inline.h"
#include "hw/psx_intrinsics.h"

typedef struct BillboardPoly {
    unsigned int w0;
    unsigned int w4;
    unsigned int w8;
    unsigned int rgb;
} BillboardPoly;

typedef struct BillboardRenderCtx {
    char pad_0[40];
    unsigned short ot_shift;
    char pad_1[184 - 42];
    SVECTOR v[4];
    ScratchSubdivVert *subdiv_stk[22];
    ScratchSubdivVert subdiv_v[38];
    unsigned char pad_2[8];
    short billboard_axis_y;
    unsigned short billboard_axis_x;
    char pad_3[940 - 924];
    unsigned short *fog_lut;
    unsigned int *tex_tbl;
    unsigned int *ot;
    ClipGpuPolyFT4 *pkt;
} BillboardRenderCtx;

char *draw_course_billboards(BillboardRenderCtx *ctx, char *poly_ptr, int count)
{
    BillboardPoly *poly = poly_ptr;
    SVECTOR *buf;
    ClipGpuPolyFT4 *pkt;
    unsigned int *tex_tbl;
    unsigned int *ot;
    unsigned short *fog_lut;
    unsigned int ot_shift;

    buf = ctx->v;
    if (count == 0) {
        return poly;
    }
    {
        int a = ctx->billboard_axis_y << 16;
        unsigned int b = ctx->billboard_axis_x;
        GTE_CTC2(8, b);
        GTE_CTC2(9, a);
        GTE_CTC2(10, 0);
        GTE_CTC2(11, 0);
        GTE_CTC2(12, 0);
    }
    pkt = ctx->pkt;
    tex_tbl = ctx->tex_tbl;
    ot = ctx->ot;
    fog_lut = ctx->fog_lut;
    ot_shift = ctx->ot_shift;
    while (count-- != 0) {
        unsigned int w8;
        int x;
        unsigned int w4;
        int h0, h, tx, y, dx, dy, lx, ly;
        int flag, sxy0, sz0, sz1, sz3;
        unsigned int *ot_e;

        w8 = poly->w8;
        x = poly->w0;
        GTE_MTC2(9, w8 & 0xffff);
        h0 = w8 >> 16;
        *(unsigned int *)buf = x;
        GTE_MVMVA(0x4be012);
        w4 = poly->w4;
        x = buf[0].vx;
        y = buf[0].vy;
        h = (int)w4 + h0;
        tx = (int)w4 >> 16;
        GTE_MFC2(9, dx);
        GTE_MFC2(10, dy);
        lx = x - dx;
        ly = y + dy;
        buf[0].vx = lx;
        buf[0].vy = ly;
        buf[0].vz = h;
        GTE_LWC2_OFF_NR(0, 0, buf);
        GTE_LWC2_OFF_NR(1, 4, buf);
        /* Signed trapping add/sub inside the GTE vertex load delay window. */
        PSX_ADD_TRAP(dx, x, dx);
        PSX_SUB_TRAP(dy, y, dy);
        GTE_RTPS();
        GTE_LWC2_RAW(6, poly->rgb);
        buf[1].vx = dx;
        buf[1].vy = dy;
        buf[1].vz = h;
        buf[2].vx = lx;
        buf[2].vy = ly;
        buf[2].vz = w4;
        buf[3].vx = dx;
        buf[3].vy = dy;
        buf[3].vz = w4;
        GTE_GET_FLAG(flag);
        GTE_SWC2_RAW(14, pkt->xy0);
        GTE_MFC2(14, sxy0);
        GTE_MFC2(19, sz0);
        GTE_LWC2_OFF_NR(0, 8, buf);
        GTE_LWC2_OFF_NR(1, 12, buf);
        GTE_LWC2_OFF_NR(2, 16, buf);
        GTE_LWC2_OFF_NR(3, 20, buf);
        GTE_LWC2_OFF_NR(4, 24, buf);
        GTE_LWC2_OFF_NR(5, 28, buf);
        GTE_RTPT();
        w8 = (unsigned int)((char *)tex_tbl + (tx << 5));
        if (flag >= 0) {
            unsigned int *tex = (unsigned int *)w8;
            unsigned int uv0 = tex[1];
            unsigned int uv1 = tex[2];
            unsigned int uv2 = tex[3];
            int sz2;
            pkt->uv0 = uv0;
            pkt->uv1 = uv1;
            pkt->uv2 = uv2;
            SWL_OFF(uv2, pkt, 37);
            GTE_GET_FLAG(flag);
            GTE_MFC2(17, sz1);
            GTE_MFC2(18, sz2);
            GTE_MFC2(19, sz3);
            if (flag >= 0) {
                unsigned int tag, ot_next;
                sz0 = (sz0 + sz1 + sz2 + sz3) >> 2;
                sz0 >>= ot_shift;
                if (sz0 >= 4096) {
                    sz0 = 4095;
                }
                tag = (unsigned int)sz0 << 1;
                tag += (unsigned int)fog_lut;
                flag = *(unsigned short *)tag;
                tag = (unsigned int)sz0 << 2;
                ot_e = (unsigned int *)((char *)ot + tag);
                GTE_SWC2_RAW(12, pkt->xy1);
                GTE_SWC2_RAW(13, pkt->xy2);
                GTE_SWC2_RAW(14, pkt->xy3);
                GTE_GET_SXY0(sz2);
                GTE_MFC2(13, sz3);
                GTE_MFC2(14, sz0);
                GTE_SET_IR0(flag);
                tag = 0x09000000;
                pkt->tag = tag;
                GTE_DPCS();
                ot_next = sxy0 & sz2;
                ot_next &= sz3;
                ot_next &= sz0;
                ot_next &= 0x80008000;
                if (ot_next == 0) {
                    unsigned int sh;
                    GTE_SWC2_RAW(22, pkt->rgb0);
                    sh = (unsigned int)pkt << 8;
                    LWL_OFF(ot_next, ot_e, 2);
                    SWL_OFF(sh, ot_e, 2);
                    SWL_OFF(ot_next, pkt, 2);
                    pkt++;
                }
            }
        }
        poly++;
    }
    ctx->pkt = pkt;
    return poly;
}
