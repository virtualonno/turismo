#include "gtmain_internal.h"
#include "gt_render.h"
#include "gte_inline.h"

typedef struct {
    unsigned int w0;
    unsigned int w4;
    unsigned int w8;
    unsigned int rgb;
} BillboardPoly;

typedef struct BillboardRenderCtx {
    char pad_0[40];
    unsigned short ot_shift;
    char pad_1[184 - 42];
    BillboardVec v[4];
    char pad_2[920 - 216];
    short billboard_axis_y;
    unsigned short billboard_axis_x;
    char pad_3[940 - 924];
    unsigned short *fog_lut;
    unsigned int *tex_tbl;
    unsigned int *ot;
    BillboardPkt *pkt;
} BillboardRenderCtx;

void *draw_course_billboards(BillboardRenderCtx *ctx, void *poly_ptr, int count)
{
    BillboardPoly *poly = poly_ptr;
    BillboardVec *buf;
    BillboardPkt *pkt;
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
        GTE_CTC2_NR(8, b);
        GTE_CTC2_NR(9, a);
        __asm__ volatile (".set push\n\t.set noreorder\n\tctc2 %0, $10\n\tctc2 %0, $11\n\tctc2 %0, $12\n\t.set pop" : : "r"(0));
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
        GTE_MTC2_PLAIN(9, w8 & 0xffff);
        h0 = w8 >> 16;
        *(unsigned int *)buf = x;
        GTE_MVMVA(0x4be012);
        w4 = poly->w4;
        x = buf[0].x;
        y = buf[0].y;
        h = (int)w4 + h0;
        tx = (int)w4 >> 16;
        GTE_MFC2(9, dx);
        GTE_MFC2(10, dy);
        lx = x - dx;
        ly = y + dy;
        buf[0].x = lx;
        buf[0].y = ly;
        buf[0].z = h;
        GTE_LWC2_OFF_NR(0, buf, 0);
        GTE_LWC2_OFF_NR(1, buf, 4);
        /* Signed trapping add/sub inside the GTE vertex load delay window. */
        __asm__ volatile ("add %0, %1, %2" : "=r"(dx) : "r"(x), "0"(dx));
        __asm__ volatile ("sub %0, %1, %2" : "=r"(dy) : "r"(y), "0"(dy));
        GTE_RTPS();
        GTE_LWC2_RAW(6, poly->rgb);
        buf[1].x = dx;
        buf[1].y = dy;
        buf[1].z = h;
        buf[2].x = lx;
        buf[2].y = ly;
        buf[2].z = w4;
        buf[3].x = dx;
        buf[3].y = dy;
        buf[3].z = w4;
        GTE_GET_FLAG(flag);
        GTE_SWC2_RAW(14, pkt->xy0);
        GTE_MFC2(14, sxy0);
        GTE_MFC2(19, sz0);
        GTE_LWC2_OFF_NR(0, buf, 8);
        GTE_LWC2_OFF_NR(1, buf, 12);
        GTE_LWC2_OFF_NR(2, buf, 16);
        GTE_LWC2_OFF_NR(3, buf, 20);
        GTE_LWC2_OFF_NR(4, buf, 24);
        GTE_LWC2_OFF_NR(5, buf, 28);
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
                    GTE_SWC2_RAW(22, pkt->rgb);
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
