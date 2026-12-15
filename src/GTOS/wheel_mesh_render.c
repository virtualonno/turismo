#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <inline_c.h>
#include "camera_view.h"
#include "car_model_render.h"
#include "gtos_internal.h"
#include "wheel_mesh.h"

extern void *k_wheel_lod_mesh_table[5];

void matrix_mul_svec(SVECTOR *out, const MATRIX *matrix, const SVECTOR *in);

void set_mv_matrix_neg_y(RenderCtx *ctx, void *mat);

/* Normalizes wheel world deltas into GTE 16-bit precision, computes the camera-space modelview transform, and submits the wheel LOD's POLY_FT4 quads. */
void wheel_mesh_render(WheelMeshRenderCtx *ctx, int scale, int model_idx)
{
    WheelMeshRenderCtx *p1 = ctx;
    WheelMeshRenderCtx *p2 = ctx;
    ObjXform *xf = &ctx->obj_xf;
    int dx, dy, dz;
    int m, t;
    int lzc, exp, bits, s;
    short *inv;
    short *obj_mat;
    short *cam_mat;
    short *mv_mat;
    WheelMesh *mesh;
    int count;

    {
        int x0 = xf->pos[0];
        int y0 = xf->pos[1];
        int z0 = xf->pos[2];
        dx = x0 - ctx->cam_pos[0];
        dy = y0 - ctx->cam_pos[1];
        dz = z0 - ctx->cam_pos[2];
    }
    ctx->rel_pos[0] = dx;
    ctx->rel_pos[1] = dy;
    ctx->rel_pos[2] = dz;

    __asm__ volatile ("mtc2 %1, $30; nop; nop; mfc2 %0, $31" : "=r"(lzc) : "r"(scale));
    exp = 31 - lzc;

    m = dx;
    if (dx < 0) m = -dx;
    t = dy;
    if (dy < 0) t = -dy;
    m |= t;
    t = dz;
    if (dz < 0) t = -dz;
    m |= t;

    {
        int pos_lzc;
        __asm__ volatile ("mtc2 %1, $30; nop; nop; mfc2 %0, $31" : "=r"(pos_lzc) : "r"(m));
        bits = 31 - pos_lzc;
    }

    s = exp + 1;
    if (bits < s) {
        bits = s;
    }
    s = bits - s;
    bits -= 13;
    if (bits < 0) {
        bits = 0;
    }
    dx >>= bits;
    dy >>= bits;
    dz >>= bits;
    exp -= 12;
    p1->pos_shift = bits;
    p1->mat_shift = s;
    p2->rel_svec.vx = dx;
    p2->rel_svec.vy = dy;
    p2->rel_svec.vz = dz;

    if (exp > 0) {
        scale >>= exp;
    } else if (exp < 0) {
        scale <<= -exp;
    }

    inv = p2->inv_mat;
    obj_mat = xf->mat;
    matrix_transpose(inv, obj_mat);
    matrix_scale(inv, (int *)inv, (short)-scale);
    matrix_mul_svec(&p1->obj_cam, (const MATRIX *)inv, &p2->rel_svec);

    cam_mat = p1->cam_mat;
    gte_set_rot_neg_y((unsigned int *)cam_mat);
    GTE_LWC2(0, p2->rel_svec.vx);
    GTE_LWC2(1, p2->rel_svec.vz);
    GTE_RTV0();
    GTE_SWC2_V(9, p1->cam_trans[0]);
    GTE_SWC2_V(10, p1->cam_trans[1]);
    GTE_SWC2_V(11, p1->cam_trans[2]);
    {
        int tx, ty;
        volatile int *tr = p1->cam_trans;
        tx = tr[0];
        ty = tr[1];
        __asm__ volatile ("ctc2 %0, $5" : : "r"(tx));
        tx = tr[2];
        __asm__ volatile ("ctc2 %0, $6" : : "r"(ty));
        __asm__ volatile ("ctc2 %0, $7" : : "r"(tx));
    }

    mv_mat = p1->mv_mat;
    matrix_mul(mv_mat, (int *)cam_mat, (int *)obj_mat);
    matrix_scale(mv_mat, (int *)mv_mat, (short)scale);
    matrix_shift_right(mv_mat, mv_mat, s);
    set_mv_matrix_neg_y((RenderCtx *)p1, mv_mat);
    gte_load_clip_planes((unsigned int *)p1);

    mesh = k_wheel_lod_mesh_table[model_idx];
    count = mesh->quad_count;
    if (count != 0) {
        WheelQuad *quad = mesh->quads;
        unsigned int code = 0x2d000000;
        unsigned int tag = 0x09000000;
        unsigned int *ot = ctx->ot;
        int shift = ctx->pos_shift;
        int flip = ctx->flip;
        PolyFT4Packed *pkt = (PolyFT4Packed *)g_gpu_pkt_ptr;
        unsigned int w0 = quad->words[0];
        unsigned int w1 = quad->words[1];
        unsigned int w2 = quad->words[2];
        unsigned int w3 = quad->words[3];
        unsigned int w4 = quad->words[4];
        unsigned int w5 = quad->words[5];

        do {
            unsigned int v3z;
            int flag1;
            int flag2;
            int sz1, sz2, sz3;
            int opz1, clut_or_sz;
            unsigned short tpage;

            GTE_MTC2_6(w2, w3, w4, w5, w0, w1);
            SWL_OFF(w1, pkt, 13);
            SWL_OFF(w3, pkt, 21);
            GTE_RTPT();

            w0 = quad[1].words[0];
            w1 = quad[1].words[1];
            w2 = quad[1].words[2];
            w3 = quad[1].words[3];
            v3z = quad->words[7];
            __asm__ volatile ("cfc2 %0, $31" : "=r"(flag1));
            GTE_SWC2(12, pkt->w.xy1);
            GTE_MFC2(17, sz1);
            GTE_MFC2(18, sz2);
            GTE_MFC2(19, sz3);
            SWL_OFF(w5, pkt, 37);
            SWL_OFF(v3z, pkt, 29);
            GTE_NCLIP();

            sz1 += sz2;
            sz1 += sz3;
            __asm__ volatile (
                ".set noreorder\n\t"
                "lwc2 $0, %1\n\t"
                "mtc2 %2, $1\n\t"
                "mfc2 %0, $24\n\t"
                ".set reorder"
                : "=r"(opz1) : "m"(quad->words[6]), "r"(v3z));
            clut_or_sz = ctx->clut;
            tpage = ctx->tpage;
            GTE_RTPS();

            w4 = quad[1].words[4];
            w5 = quad[1].words[5];
            pkt->w.rgb0 = code;
            pkt->w.tag = tag;
            pkt->s.clut = clut_or_sz;
            pkt->s.tpage = tpage;
            if (flip == 0) {
                opz1 = -opz1;
            }
            __asm__ volatile ("cfc2 %0, $31" : "=r"(flag2));
            GTE_MFC2(19, clut_or_sz);
            {
                int opz2 = flag1 | flag2;
                count--;
                GTE_NCLIP();

                sz1 += clut_or_sz;
                if (opz2 >= 0) {
                    unsigned int *ot_e;
                    int vis;
                    sz1 = (int)((unsigned int)sz1 << shift);
                    sz1 >>= 15;
                    if (sz1 >= 4096) {
                        sz1 = 4095;
                    }
                    ot_e = &ot[sz1];
                    GTE_MFC2(24, opz2);
                    GTE_SWC2(12, pkt->w.xy3);
                    if (flip != 0) {
                        opz2 = -opz2;
                    }
                    vis = opz1 & opz2;
                    GTE_SWC2_V(13, pkt->w.xy0);
                    if (vis >= 0) {
                        GTE_SWC2(14, pkt->w.xy2);
                        ADD_PRIM(ot_e, pkt);
                        pkt++;
                    }
                }
            }
            quad++;
        } while (count != 0);
        g_gpu_pkt_ptr = pkt;
    }
}
