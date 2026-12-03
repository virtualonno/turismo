#include <sys/types.h>
#include <libgte.h>
#include <inline_c.h>
#include "gt_render.h"
#include "gtmain_internal.h"

/* DMA packet length tags and GP0 flat-shaded black primitive command words. */
#define SHADOW_DMA_TAG_F3   (4 << 24)
#define SHADOW_DMA_TAG_F4   (5 << 24)
#define SHADOW_GP0_FLAT_F3  (0x20 << 24)
#define SHADOW_GP0_FLAT_F4  (0x28 << 24)


void gtmain_matrix_transpose(short *, short *);
void gtmain_matrix_mul(short *, short *, short *);
void gte_load_matrix_neg_y(short *);
void gtmain_matrix_scale(short *, short *, int);
void gtmain_matrix_shift_right(short *, short *, int);
void gtmain_set_mv_matrix_neg_y(int, int);
void gte_load_frustum_matrices(void *);
int frustum_cull_points(void *, SVECTOR *, int);
void rotate_vector_short(SVECTOR *, short *, SVECTOR *);
void clip_poly_flat(void *);

typedef struct {
    unsigned short num_tris;
    unsigned short num_quads;
    unsigned short shift;
    unsigned short after_shift_padding;
    SVECTOR bbox_min;
    SVECTOR bbox_max;
    unsigned int *verts;
} ShadowMesh;

typedef struct {
    SVECTOR pos;
    short sx, sy;
    int pad[5];
} ClipVert;


typedef struct {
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
} RenderCtx;

static inline int clip_backface_test(RenderCtx *ctx)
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

void render_shadow_mesh(RenderCtx *ctx, ShadowMesh *mesh_arg)
{
    int scale = 0x10000;
    int exp = 16;
    RenderCtx *p1 = ctx;
    RenderCtx *p2 = ctx;
    ObjXform *xf = &ctx->obj_xf;
    ShadowMesh *mesh = mesh_arg;
    int dx, dy, dz;
    int m, t;
    int lzc, bits, s;
    short *cam_mat;
    short *mv_mat;
    short *obj_mat;
    int clip;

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

    m = dx;
    if (dx < 0) m = -dx;
    t = dy;
    if (dy < 0) t = -dy;
    m |= t;
    t = dz;
    if (dz < 0) t = -dz;
    m |= t;
    __asm__ volatile ("mtc2 %1, $30; nop; nop; mfc2 %0, $31" : "=r"(lzc) : "r"(m));

    s = mesh->shift;
    bits = 31 - lzc;
    s = s + exp - 16;
    if (bits < s) {
        bits = s;
    }
    s = bits - s;
    bits -= 12;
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

    cam_mat = p1->cam_mat;
    gte_load_matrix_neg_y(cam_mat);
    GTE_LWC2(0, *(unsigned int *)&p2->rel_svec.vx);
    GTE_LWC2(1, *(unsigned int *)&p2->rel_svec.vz);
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
    obj_mat = xf->mat;
    gtmain_matrix_mul(mv_mat, cam_mat, obj_mat);
    gtmain_matrix_scale(mv_mat, mv_mat, (short)scale);
    gtmain_matrix_shift_right(mv_mat, mv_mat, s);
    gtmain_set_mv_matrix_neg_y((int)p1, (int)mv_mat);
    gte_load_frustum_matrices(p1);

    {
        SVECTOR *b = p2->u184.bbox;
        int xy0 = *(volatile int *)&mesh->bbox_min;
        int xy1 = *(volatile int *)&mesh->bbox_max;
        int z0 = mesh->bbox_min.vz;
        int z1 = mesh->bbox_max.vz;
        int x0 = (xy0 << 16) >> 16;
        int x1 = (xy1 << 16) >> 16;
        int y0 = xy0 >> 16;
        int y1 = xy1 >> 16;
        b[0].vx = x0; b[0].vy = y0; b[0].vz = z0;
        b[1].vx = x1; b[1].vy = y0; b[1].vz = z0;
        b[2].vx = x0; b[2].vy = y1; b[2].vz = z0;
        b[3].vx = x1; b[3].vy = y1; b[3].vz = z0;
        b[4].vx = x0; b[4].vy = y0; b[4].vz = z1;
        b[5].vx = x1; b[5].vy = y0; b[5].vz = z1;
        b[6].vx = x0; b[6].vy = y1; b[6].vz = z1;
        b[7].vx = x1; b[7].vy = y1; b[7].vz = z1;
        clip = frustum_cull_points(p1, b, 8);
    }

    if ((clip & 0x1f) == 0) {
        short *inv = p2->inv_mat;
        unsigned int *verts;
        gtmain_matrix_transpose(inv, obj_mat);
        gtmain_matrix_scale(inv, inv, (short)-scale);
        rotate_vector_short(&p1->obj_cam, inv, &p2->rel_svec);
        {
            unsigned int mw0, mw1;
            volatile unsigned int *mat = (volatile unsigned int *)p1->mv_mat;
            mw1 = mat[0];
            mw0 = mat[1];
            __asm__ volatile ("ctc2 %0, $0" : : "r"(mw1));
            mw1 = mat[2];
            __asm__ volatile ("ctc2 %0, $1" : : "r"(mw0));
            mw0 = mat[3];
            __asm__ volatile ("ctc2 %0, $2" : : "r"(mw1));
            mw1 = mat[4];
            __asm__ volatile ("ctc2 %0, $3" : : "r"(mw0));
            __asm__ volatile ("ctc2 %0, $4" : : "r"(mw1));
        }

        verts = mesh->verts;
        ctx->pkt = g_gtmain_prim_alloc_ptr;
        if (((clip >> 16) & 0x3f) == 0) {
            int count = mesh->num_tris;
            unsigned int *pkt = ctx->pkt;
            unsigned int *v = verts;
            __asm__ ("" : "=r"(v) : "0"(v));
            if ((unsigned short)count != 0) {
                unsigned int w0, w1, w2, w3, w4, w5;
                unsigned int *ot;
                int shift;
                w0 = v[0]; w1 = v[1]; w2 = v[2]; w3 = v[3]; w4 = v[4]; w5 = v[5];
                ot = ctx->ot;
                shift = ctx->pos_shift;
                while (count != 0) {
                    int opz, sz1, sz2, sz3, cmp;
                    unsigned int *ot_e;
                    GTE_MTC2_6(w4, w5, w2, w3, w0, w1);
                    count--;
                    pkt[0] = SHADOW_DMA_TAG_F3;
                    GTE_RTPT();
                    w0 = v[6]; w1 = v[7]; w2 = v[8]; w3 = v[9];
                    GTE_NCLIP();
                    w4 = v[10]; w5 = v[11];
                    GTE_MFC2(24, opz);
                    GTE_MFC2(17, sz1);
                    pkt[1] = SHADOW_GP0_FLAT_F3;
                    if (opz >= 0) {
                        GTE_MFC2(18, sz2);
                        GTE_MFC2(19, sz3);
                        cmp = sz1 < sz2;
                        GTE_SWC2(12, pkt[4]);
                        if (cmp) sz1 = sz2;
                        __asm__ volatile ("");
                        cmp = sz1 < sz3;
                        GTE_SWC2(13, pkt[3]);
                        if (cmp) sz1 = sz3;
                        GTE_SWC2(14, pkt[2]);
                        sz1 <<= shift;
                        sz1 >>= 13;
                        if (sz1 >= 4096) sz1 = 4095;
                        ot_e = &ot[sz1];
                        ADD_PRIM(ot_e, pkt);
                        pkt += 5;
                    }
                    v += 6;
                }
                ctx->pkt = pkt;
                verts = v;
            }
            {
                int nquads = mesh->num_quads;
                unsigned int *qv = verts;
                unsigned int *qpkt = ctx->pkt;
                if ((unsigned short)nquads != 0) {
                    unsigned int w0, w1, w2, w3, w4, w5;
                    __asm__ ("" : "=r"(qv) : "0"(qv));
                    w0 = qv[0]; w1 = qv[1]; w2 = qv[2]; w3 = qv[3]; w4 = qv[4]; w5 = qv[5];
                    while (nquads != 0) {
                        int sz1, cmp, opz1, sz2, sz3, opz2;
                        unsigned int *ot, *ot_e;
                        GTE_MTC2_6(w2, w3, w4, w5, w0, w1);
                        nquads--;
                        qpkt[0] = SHADOW_DMA_TAG_F4;
                        GTE_RTPT();
                        w0 = qv[8]; w1 = qv[9]; w2 = qv[10]; w3 = qv[11];
                        GTE_NCLIP();
                        __asm__ volatile (
                            ".set noreorder\n\t"
                            "lwc2 $0, %1\n\t"
                            "lwc2 $1, %2\n\t"
                            "mfc2 %0, $24\n\t"
                            ".set reorder"
                            : "=r"(opz1) : "m"(qv[6]), "m"(qv[7]));
                        GTE_SWC2(12, qpkt[3]);
                        __asm__ volatile (
                            "mfc2 %0, $17\n\t"
                            "mfc2 %1, $18\n\t"
                            "mfc2 %2, $19"
                            : "=r"(sz1), "=r"(sz2), "=r"(sz3));
                        ot = ctx->ot;
                        __asm__ ("" : : "r"(ot));
                        cmp = sz1 < sz2;
                        GTE_RTPS();
                        opz1 = -opz1;
                        if (cmp) sz1 = sz2;
                        qpkt[1] = SHADOW_GP0_FLAT_F4;
                        cmp = sz1 < sz3;
                        if (cmp) sz1 = sz3;
                        w4 = qv[12]; w5 = qv[13];
                        GTE_MFC2(19, sz2);
                        sz3 = ctx->pos_shift;
                        __asm__ ("" : : "r"(sz3));
                        cmp = sz1 < sz2;
                        GTE_NCLIP();
                        if (cmp) sz1 = sz2;
                        sz1 = (sz1 << sz3) >> 13;
                        cmp = sz1 < 4096;
                        if (!cmp) sz1 = 4095;
                        ot_e = &ot[sz1];
                        GTE_MFC2(24, opz2);
                        GTE_SWC2(12, qpkt[5]);
                        {
                            int opz = opz1 & opz2;
                            GTE_SWC2_V(13, qpkt[2]);
                            if (opz >= 0) {
                                GTE_SWC2(14, qpkt[4]);
                                ADD_PRIM(ot_e, qpkt);
                                qpkt += 6;
                            }
                        }
                        qv += 8;
                    }
                    ctx->pkt = qpkt;
                }
            }
        } else {
            int count = mesh->num_tris;
            unsigned int *v = verts;
            unsigned int *pkt = ctx->pkt;
            int flg;
            if ((unsigned short)count != 0) {
                unsigned int w0, w1, w2, w3, w4, w5;
                int shift;
                w0 = v[0]; w1 = v[1]; w2 = v[2]; w3 = v[3]; w4 = v[4]; w5 = v[5];
                shift = ctx->pos_shift;
                while (count != 0) {
                    int sz1, cmp, opz, sz2, sz3;
                    unsigned int *ot, *ot_e;
                    int near_z;
                    GTE_MTC2_6(w4, w5, w2, w3, w0, w1);
                    pkt[0] = SHADOW_DMA_TAG_F3;
                    GTE_RTPT();
                    count--;
                    w0 = v[6]; w1 = v[7]; w2 = v[8]; w3 = v[9];
                    __asm__ volatile ("cfc2 %0, $31" : "=r"(flg));
                    GTE_MFC2(17, sz1);
                    ot = ctx->ot;
                    near_z = ctx->near_z;
                    GTE_NCLIP();
                    w4 = v[10]; w5 = v[11];
                    GTE_MFC2(24, opz);
                    GTE_MFC2(18, sz2);
                    GTE_MFC2(19, sz3);
                    cmp = sz1 < sz2;
                    GTE_SWC2(12, pkt[4]);
                    if (cmp) sz1 = sz2;
                    __asm__ volatile ("");
                    cmp = sz1 < sz3;
                    GTE_SWC2(13, pkt[3]);
                    if (cmp) sz1 = sz3;
                    __asm__ volatile ("");
                    cmp = sz1 < near_z;
                    if (!cmp) {
                        sz1 = (sz1 << shift) >> 13;
                        cmp = sz1 < 4096;
                        if (!cmp) sz1 = 4095;
                        ot_e = &ot[sz1];
                        if (flg < 0) {
                            __asm__ volatile (
                                "swc2 $0, %0\n\tswc2 $1, %1\n\t"
                                "swc2 $2, %2\n\tswc2 $3, %3\n\t"
                                "swc2 $4, %4\n\tswc2 $5, %5"
                                : "=m"(*(int *)&ctx->clip_v[2].pos.vx), "=m"(*(int *)&ctx->clip_v[2].pos.vz),
                                  "=m"(*(int *)&ctx->clip_v[1].pos.vx), "=m"(*(int *)&ctx->clip_v[1].pos.vz),
                                  "=m"(*(int *)&ctx->clip_v[0].pos.vx), "=m"(*(int *)&ctx->clip_v[0].pos.vz));
                            opz = clip_backface_test(ctx);
                        }
                        GTE_SWC2(14, pkt[2]);
                        if (opz >= 0) {
                            int minv, x1, x2, maxx, cx1, c2, limx, spanx, cap;
                            GTE_SWC2(12, *(int *)&ctx->clip_v[2].sx);
                            GTE_SWC2(13, *(int *)&ctx->clip_v[1].sx);
                            GTE_SWC2(14, *(int *)&ctx->clip_v[0].sx);
                            minv = ctx->clip_v[0].sx;
                            x1 = ctx->clip_v[1].sx;
                            x2 = ctx->clip_v[2].sx;
                            maxx = minv;
                            cx1 = x1 < minv;
                            c2 = minv < x1;
                            if (cx1) minv = x1;
                            if (c2) maxx = x1;
                            cx1 = x2 < minv;
                            c2 = maxx < x2;
                            if (cx1) minv = x2;
                            cap = 1023;
                            if (c2) maxx = x2;
                            limx = ctx->scr_w;
                            spanx = maxx - minv;
                            if (maxx > 0 && minv < limx) {
                                int y2, maxy, cy1, limy, spany;
                                minv = cap - spanx;
                                flg |= minv;
                                minv = ctx->clip_v[0].sy;
                                x1 = ctx->clip_v[1].sy;
                                y2 = ctx->clip_v[2].sy;
                                maxy = minv;
                                cy1 = x1 < minv;
                                c2 = minv < x1;
                                if (cy1) minv = x1;
                                if (c2) maxy = x1;
                                cy1 = y2 < minv;
                                c2 = maxy < y2;
                                if (cy1) minv = y2;
                                cap = 511;
                                if (c2) maxy = y2;
                                limy = ctx->scr_h;
                                spany = maxy - minv;
                                if (maxy > 0 && minv < limy) {
                                    minv = cap - spany;
                                    flg |= minv;
                                    pkt[1] = SHADOW_GP0_FLAT_F3;
                                    if (flg < 0) {
                                        __asm__ volatile (
                                            "swc2 $0, %0\n\tswc2 $1, %1\n\t"
                                            "swc2 $2, %2\n\tswc2 $3, %3\n\t"
                                            "swc2 $4, %4\n\tswc2 $5, %5"
                                            : "=m"(*(int *)&ctx->clip_v[2].pos.vx), "=m"(*(int *)&ctx->clip_v[2].pos.vz),
                                              "=m"(*(int *)&ctx->clip_v[1].pos.vx), "=m"(*(int *)&ctx->clip_v[1].pos.vz),
                                              "=m"(*(int *)&ctx->clip_v[0].pos.vx), "=m"(*(int *)&ctx->clip_v[0].pos.vz));
                                        ctx->clip_ot = ot_e;
                                        ctx->clip_pkt = pkt;
                                        ctx->u184.clip_nverts = 3;
                                        ctx->clip_rgb = SHADOW_GP0_FLAT_F3;
                                        clip_poly_flat(ctx);
                                        pkt = ctx->clip_pkt_out;
                                        w0 = v[6]; w1 = v[7]; w2 = v[8]; w3 = v[9]; w4 = v[10]; w5 = v[11];
                                    } else {
                                        ADD_PRIM(ot_e, pkt);
                                        pkt += 5;
                                    }
                                }
                            }
                        }
                    }
                    v += 6;
                }
                ctx->pkt = pkt;
                verts = v;
            }
            count = mesh->num_quads;
            pkt = ctx->pkt;
            v = verts;
            if ((unsigned short)count != 0) {
                unsigned int w0, w1, w2, w3, w4, w5;
                w0 = v[0]; w1 = v[1]; w2 = v[2]; w3 = v[3]; w4 = v[4]; w5 = v[5];
                while (count != 0) {
                    int rtps_flag, cmp, opz1, sz1, sz2, sz3, sz4, opz2;
                    unsigned int *ot, *ot_e;
                    int near_z, shift;
                    GTE_MTC2_6(w2, w3, w4, w5, w0, w1);
                    pkt[0] = SHADOW_DMA_TAG_F4;
                    GTE_RTPT();
                    count--;
                    w0 = v[8]; w1 = v[9]; w2 = v[10]; w3 = v[11];
                    __asm__ volatile ("cfc2 %0, $31" : "=r"(flg));
                    GTE_SWC2(12, pkt[3]);
                    GTE_SWC2(12, *(int *)&ctx->clip_v[1].sx);
                    __asm__ volatile ("swc2 $0, %0\n\tswc2 $1, %1" : "=m"(*(int *)&ctx->clip_v[1].pos.vx), "=m"(*(int *)&ctx->clip_v[1].pos.vz));
                    ot = ctx->ot;
                    near_z = ctx->near_z;
                    GTE_NCLIP();
                    __asm__ volatile (
                        ".set noreorder\n\t"
                        "lwc2 $0, %1\n\t"
                        "lwc2 $1, %2\n\t"
                        "mfc2 %0, $24\n\t"
                        ".set reorder"
                        : "=r"(opz1) : "m"(v[6]), "m"(v[7]));
                    GTE_MFC2(17, sz1);
                    GTE_MFC2(18, sz2);
                    GTE_MFC2(19, sz3);
                    shift = ctx->pos_shift;
                    __asm__ ("" : : "r"(shift));
                    cmp = sz1 < sz2;
                    GTE_RTPS();
                    pkt[1] = SHADOW_GP0_FLAT_F4;
                    if (cmp) sz1 = sz2;
                    opz1 = -opz1;
                    cmp = sz1 < sz3;
                    if (cmp) sz1 = sz3;
                    w4 = v[12]; w5 = v[13];
                    __asm__ volatile ("cfc2 %0, $31" : "=r"(rtps_flag));
                    GTE_MFC2(19, sz4);
                    flg |= rtps_flag;
                    cmp = sz1 < sz4;
                    GTE_NCLIP();
                    if (cmp) sz1 = sz4;
                    cmp = sz1 < near_z;
                    sz1 = (sz1 << shift) >> 13;
                    if (!cmp) {
                        cmp = sz1 < 4096;
                        if (!cmp) sz1 = 4095;
                        ot_e = &ot[sz1];
                        GTE_MFC2(24, opz2);
                        opz1 &= opz2;
                        if (flg < 0) {
                            __asm__ volatile (
                                "swc2 $0, %0\n\tswc2 $1, %1\n\t"
                                "swc2 $2, %2\n\tswc2 $3, %3\n\t"
                                "swc2 $4, %4\n\tswc2 $5, %5"
                                : "=m"(*(int *)&ctx->clip_v[3].pos.vx), "=m"(*(int *)&ctx->clip_v[3].pos.vz),
                                  "=m"(*(int *)&ctx->clip_v[2].pos.vx), "=m"(*(int *)&ctx->clip_v[2].pos.vz),
                                  "=m"(*(int *)&ctx->clip_v[0].pos.vx), "=m"(*(int *)&ctx->clip_v[0].pos.vz));
                            opz1 = clip_backface_test(ctx);
                        }
                        GTE_SWC2(12, *(int *)&ctx->clip_v[2].sx);
                        if (opz1 >= 0) {
                            int minx, x1, x2, maxx, cx1, cx2, limx, spanx, capx;
                            GTE_SWC2(13, *(int *)&ctx->clip_v[0].sx);
                            GTE_SWC2(14, *(int *)&ctx->clip_v[3].sx);
                            minx = ctx->clip_v[0].sx;
                            x1 = ctx->clip_v[1].sx;
                            maxx = minx;
                            cx1 = x1 < minx;
                            cx2 = minx < x1;
                            if (cx1) minx = x1;
                            x2 = ctx->clip_v[2].sx;
                            if (cx2) maxx = x1;
                            cx1 = x2 < minx;
                            cx2 = maxx < x2;
                            if (cx1) minx = x2;
                            x1 = ctx->clip_v[3].sx;
                            if (cx2) maxx = x2;
                            cx1 = x1 < minx;
                            cx2 = maxx < x1;
                            if (cx1) minx = x1;
                            capx = 1023;
                            if (cx2) maxx = x1;
                            limx = ctx->scr_w;
                            spanx = maxx - minx;
                            if (maxx > 0 && minx < limx) {
                                int miny, y1, y2, maxy, cy1, cy2, limy, spany, capy;
                                flg |= capx - spanx;
                                miny = ctx->clip_v[0].sy;
                                y1 = ctx->clip_v[1].sy;
                                maxy = miny;
                                cy1 = y1 < miny;
                                cy2 = miny < y1;
                                if (cy1) miny = y1;
                                y2 = ctx->clip_v[2].sy;
                                if (cy2) maxy = y1;
                                cy1 = y2 < miny;
                                cy2 = maxy < y2;
                                if (cy1) miny = y2;
                                y1 = ctx->clip_v[3].sy;
                                if (cy2) maxy = y2;
                                cy1 = y1 < miny;
                                cy2 = maxy < y1;
                                if (cy1) miny = y1;
                                capy = 511;
                                if (cy2) maxy = y1;
                                limy = ctx->scr_h;
                                spany = maxy - miny;
                                if (maxy > 0 && miny < limy) {
                                    flg |= capy - spany;
                                    if (flg < 0) {
                                        __asm__ volatile (
                                            "swc2 $0, %0\n\tswc2 $1, %1\n\t"
                                            "swc2 $2, %2\n\tswc2 $3, %3\n\t"
                                            "swc2 $4, %4\n\tswc2 $5, %5"
                                            : "=m"(*(int *)&ctx->clip_v[3].pos.vx), "=m"(*(int *)&ctx->clip_v[3].pos.vz),
                                              "=m"(*(int *)&ctx->clip_v[2].pos.vx), "=m"(*(int *)&ctx->clip_v[2].pos.vz),
                                              "=m"(*(int *)&ctx->clip_v[0].pos.vx), "=m"(*(int *)&ctx->clip_v[0].pos.vz));
                                        ctx->u184.clip_nverts = 4;
                                        ctx->clip_ot = ot_e;
                                        ctx->clip_pkt = pkt;
                                        ctx->clip_rgb = SHADOW_GP0_FLAT_F4;
                                        clip_poly_flat(ctx);
                                        pkt = ctx->clip_pkt_out;
                                        w0 = v[8]; w1 = v[9]; w2 = v[10]; w3 = v[11]; w4 = v[12]; w5 = v[13];
                                    } else {
                                        ADD_PRIM(ot_e, pkt);
                                        GTE_SWC2(12, pkt[5]);
                                        GTE_SWC2(13, pkt[2]);
                                        GTE_SWC2(14, pkt[4]);
                                        pkt += 6;
                                    }
                                }
                            }
                        }
                    }
                    v += 8;
                }
                ctx->pkt = pkt;
            }
        }
        g_gtmain_prim_alloc_ptr = ctx->pkt;
    }
}
asm("\t.globl\tcar_shadow_render\ncar_shadow_render = render_shadow_mesh\n");
