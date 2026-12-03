#ifndef SHADOW_RENDER_CTX_H
#define SHADOW_RENDER_CTX_H

#include <sys/types.h>
#include <libgte.h>
#include "gt_render.h"
#include "shadow.h"

typedef struct ShadowRenderCtx {
    short camera_ptr_lo;
    short camera_ptr_hi;
    short scr_w;        /* 4 */
    short scr_h;        /* 6 */
    unsigned short near_z; /* 8 */
    short after_near_z_padding[15];
    unsigned short pos_shift; /* 40 */
    short mat_shift;    /* 42 */
    int cam_pos[3];     /* 44, 48, 52 */
    SVECTOR obj_cam;    /* 56 */
    short cam_mat[10];  /* 64 */
    int cam_trans[3];   /* 84, 88, 92 */
    short mv_mat[10];   /* 96 */
    int after_mv_mat_padding[10];
    unsigned int clip_rgb; /* 156 */
    int after_clip_rgb_padding[2];
    void *clip_ot;      /* 168 */
    void *clip_pkt;     /* 172 */
    int after_clip_pkt_padding;
    void *clip_pkt_out; /* 180 */
    union {
        SVECTOR bbox[8];
        short clip_nverts;
    } u184;             /* 184..247 */
    short inv_mat[10];  /* 248 */
    int rel_pos[3];     /* 268, 272, 276 */
    SVECTOR rel_svec;   /* 280 */
    int after_rel_svec_padding[9];
    ClipVert clip_v[4]; /* 324, 356, 388, 420 */
    int after_clip_verts_padding[103];
    ObjXform obj_xf;    /* 864..903 */
    int after_obj_xf_padding[6];
    unsigned int *ot;   /* 928 */
    unsigned int *pkt;  /* 932 */
} ShadowRenderCtx;

#ifdef __GNUC__
static inline int clip_backface_test(ShadowRenderCtx *ctx)
{
    int x = ctx->obj_cam.vx;
    int y = ctx->obj_cam.vy;
    int z = ctx->obj_cam.vz;
    int mat_word_a, mat_word_b, mat_word_c;
    int n1, n2, n3;

    {
        int e1x, e1y, e1z, b0, t, b2;
        int c0, c2;
        e1x = ctx->clip_v[1].pos.vx;
        e1y = ctx->clip_v[1].pos.vy;
        e1x -= x;
        __asm__ volatile ("ctc2 %0, $0" : : "r"(e1x));
        e1y -= y;
        e1z = ctx->clip_v[1].pos.vz;
        __asm__ volatile ("ctc2 %0, $2" : : "r"(e1y));
        b0 = ctx->clip_v[2].pos.vx;
        e1z -= z;
        __asm__ volatile ("ctc2 %0, $4" : : "r"(e1z));
        b0 -= x;
        t = ctx->clip_v[2].pos.vy;
        __asm__ volatile ("mtc2 %0, $9" : : "r"(b0));
        b2 = ctx->clip_v[2].pos.vz;
        t -= y;
        __asm__ volatile ("mtc2 %0, $10" : : "r"(t));
        b2 -= z;
        __asm__ volatile ("mtc2 %0, $11" : : "r"(b2));

        c0 = ctx->clip_v[0].pos.vx;
        t = ctx->clip_v[0].pos.vy;
        GTE_OP0();
        c2 = ctx->clip_v[0].pos.vz;
        c0 -= x;
        t -= y;
        c2 -= z;
        GTE_MFC2(25, x);
        GTE_MFC2(26, y);
        GTE_MFC2(27, z);
        __asm__ volatile (
            ".set noreorder\n\t"
            "mtc2 %0, $9\n\t"
            "mtc2 %1, $10\n\t"
            "mtc2 %2, $11\n\t"
            ".set reorder"
            : : "r"(c0), "r"(t), "r"(c2));
    }

    __asm__ volatile ("ctc2 %0, $16" : : "r"((x & 0xfff) | ((y & 0xfff) << 16)));
    x >>= 12;
    y >>= 12;
    __asm__ volatile ("ctc2 %0, $17" : : "r"((z & 0xfff) | ((x & 0xfff) << 16)));
    z >>= 12;
    x >>= 12;
    __asm__ volatile ("ctc2 %0, $18" : : "r"((y & 0xfff) | ((z & 0xfff) << 16)));
    y >>= 12;
    z >>= 12;
    __asm__ volatile ("ctc2 %0, $19" : : "r"((x & 0xffff) | (y << 16)));
    __asm__ volatile ("ctc2 %0, $20" : : "r"(z));

    mat_word_a = *(volatile int *)&ctx->mv_mat[0];
    mat_word_b = *(volatile int *)&ctx->mv_mat[4];
    GTE_LCIR_SF0();
    mat_word_c = *(int *)&ctx->mv_mat[8];
    __asm__ volatile ("ctc2 %0, $0" : : "r"(mat_word_a));
    __asm__ volatile ("ctc2 %0, $2" : : "r"(mat_word_b));
    __asm__ volatile (
        ".set noreorder\n\t"
        "ctc2 %1, $4\n\t"
        "mfc2 %0, $25\n\t"
        ".set reorder"
        : "=r"(n1)
        : "r"(mat_word_c));
    GTE_MFC2(26, n2);
    GTE_MFC2(27, n3);
    n1 >>= 12;
    n2 += n1;
    n2 >>= 12;
    return n3 + n2;
}
#endif

#endif /* SHADOW_RENDER_CTX_H */
