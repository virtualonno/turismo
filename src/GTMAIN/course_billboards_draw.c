#include "gtmain_internal.h"

typedef struct {
    unsigned int w0;
    unsigned int w4;
    unsigned int w8;
    unsigned int rgb;
} BillboardPoly;



typedef struct {
    char before_ot_shift_padding[40];
    unsigned short ot_shift;
    char pad2a[184 - 42];
    BillboardVec v[4];
    char after_verts_padding[920 - 216];
    short f920;
    unsigned short f922;
    char pad39c[940 - 924];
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
        int a = ctx->f920 << 16;
        unsigned int b = ctx->f922;
        __asm__ volatile (".set push\n\t.set noreorder\n\tctc2 %0, $8\n\t.set pop" : : "r"(b));
        __asm__ volatile (".set push\n\t.set noreorder\n\tctc2 %0, $9\n\t.set pop" : : "r"(a));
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
        __asm__ volatile ("mtc2 %0, $9" : : "r"(w8 & 0xffff));
        h0 = w8 >> 16;
        *(unsigned int *)buf = x;
        __asm__ volatile ("nop; nop; c2 0x4be012");
        w4 = poly->w4;
        x = buf[0].x;
        y = buf[0].y;
        h = (int)w4 + h0;
        tx = (int)w4 >> 16;
        __asm__ volatile ("mfc2 %0, $9" : "=r"(dx));
        __asm__ volatile ("mfc2 %0, $10" : "=r"(dy));
        lx = x - dx;
        ly = y + dy;
        buf[0].x = lx;
        buf[0].y = ly;
        buf[0].z = h;
        __asm__ volatile (".set push\n\t.set noreorder\n\tlwc2 $0, 0(%0)\n\t.set pop" : : "r"(buf));
        __asm__ volatile (".set push\n\t.set noreorder\n\tlwc2 $1, 4(%0)\n\t.set pop" : : "r"(buf));
        /* Retail emits trapping add/sub (not GCC's addu/subu) inside the GTE load delay window. */
        __asm__ volatile ("add %0, %1, %2" : "=r"(dx) : "r"(x), "0"(dx));
        __asm__ volatile ("sub %0, %1, %2" : "=r"(dy) : "r"(y), "0"(dy));
        __asm__ volatile ("nop; nop; c2 0x180001");
        __asm__ volatile ("lwc2 $6, %0" : : "m"(poly->rgb));
        buf[1].x = dx;
        buf[1].y = dy;
        buf[1].z = h;
        buf[2].x = lx;
        buf[2].y = ly;
        buf[2].z = w4;
        buf[3].x = dx;
        buf[3].y = dy;
        buf[3].z = w4;
        __asm__ volatile ("cfc2 %0, $31" : "=r"(flag));
        __asm__ volatile ("swc2 $14, %0" : "=m"(pkt->xy0));
        __asm__ volatile ("mfc2 %0, $14" : "=r"(sxy0));
        __asm__ volatile ("mfc2 %0, $19" : "=r"(sz0));
        __asm__ volatile (".set push\n\t.set noreorder\n\tlwc2 $0, 8(%0)\n\t.set pop" : : "r"(buf));
        __asm__ volatile (".set push\n\t.set noreorder\n\tlwc2 $1, 12(%0)\n\t.set pop" : : "r"(buf));
        __asm__ volatile (".set push\n\t.set noreorder\n\tlwc2 $2, 16(%0)\n\t.set pop" : : "r"(buf));
        __asm__ volatile (".set push\n\t.set noreorder\n\tlwc2 $3, 20(%0)\n\t.set pop" : : "r"(buf));
        __asm__ volatile (".set push\n\t.set noreorder\n\tlwc2 $4, 24(%0)\n\t.set pop" : : "r"(buf));
        __asm__ volatile (".set push\n\t.set noreorder\n\tlwc2 $5, 28(%0)\n\t.set pop" : : "r"(buf));
        __asm__ volatile ("nop; nop; c2 0x280030");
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
            __asm__ volatile ("swl %0, 37(%1)" : : "r"(uv2), "r"(pkt) : "memory");
            __asm__ volatile ("cfc2 %0, $31" : "=r"(flag));
            __asm__ volatile ("mfc2 %0, $17" : "=r"(sz1));
            __asm__ volatile ("mfc2 %0, $18" : "=r"(sz2));
            __asm__ volatile ("mfc2 %0, $19" : "=r"(sz3));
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
                __asm__ volatile ("swc2 $12, %0" : "=m"(pkt->xy1));
                __asm__ volatile ("swc2 $13, %0" : "=m"(pkt->xy2));
                __asm__ volatile ("swc2 $14, %0" : "=m"(pkt->xy3));
                __asm__ volatile ("mfc2 %0, $12" : "=r"(sz2));
                __asm__ volatile ("mfc2 %0, $13" : "=r"(sz3));
                __asm__ volatile ("mfc2 %0, $14" : "=r"(sz0));
                __asm__ volatile ("mtc2 %0, $8" : : "r"(flag));
                tag = 0x09000000;
                pkt->tag = tag;
                __asm__ volatile ("nop; nop; c2 0x780010");
                ot_next = sxy0 & sz2;
                ot_next &= sz3;
                ot_next &= sz0;
                ot_next &= 0x80008000;
                if (ot_next == 0) {
                    unsigned int sh;
                    __asm__ volatile ("swc2 $22, %0" : "=m"(pkt->rgb));
                    sh = (unsigned int)pkt << 8;
                    __asm__ volatile ("lwl %0, 2(%1)" : "=r"(ot_next) : "r"(ot_e));
                    __asm__ volatile ("swl %0, 2(%1)" : : "r"(sh), "r"(ot_e) : "memory");
                    __asm__ volatile ("swl %0, 2(%1)" : : "r"(ot_next), "r"(pkt) : "memory");
                    pkt++;
                }
            }
        }
        poly++;
    }
    ctx->pkt = pkt;
    return poly;
}
