/* View-frustum polygon clipping and flat-shaded GPU packet emission. */
#include "gt_render.h"

#define GTE_CTC2(reg, val) __asm__ volatile ("ctc2 %0, $" #reg : : "r"(val))
#define GTE_CTC2_MEM(reg, val) __asm__ volatile ("ctc2 %0, $" #reg : : "r"(val) : "memory")
#define GTE_MTC2(reg, val) \
    __asm__ volatile (".set noreorder; mtc2 %0, $" #reg "; .set reorder" : : "r"(val))
#define GTE_MFC2_NR(reg, dst) \
    __asm__ volatile (".set noreorder; mfc2 %0, $" #reg "; .set reorder" : "=r"(dst))
#define GTE_SWC2_NR(reg, mem) \
    __asm__ volatile (".set noreorder; swc2 $" #reg ", %0; .set reorder" : "=m"(mem))

#define GTE_LOAD_MAT5(arr, c0, c1, c2, c3, c4) { \
    int _mat0 = *(volatile int *)&(arr)[0]; \
    int _mat1 = *(volatile int *)&(arr)[1]; \
    GTE_CTC2(c0, _mat0); \
    _mat0 = *(volatile int *)&(arr)[2]; \
    GTE_CTC2(c1, _mat1); \
    _mat1 = *(volatile int *)&(arr)[3]; \
    GTE_CTC2(c2, _mat0); \
    _mat0 = *(volatile int *)&(arr)[4]; \
    GTE_CTC2(c3, _mat1); \
    GTE_CTC2(c4, _mat0); \
}

#define GTE_LOAD_VEC3(arr, c0, c1, c2) { \
    int _vec0 = *(volatile int *)&(arr)[0]; \
    int _vec1 = *(volatile int *)&(arr)[1]; \
    GTE_CTC2(c0, _vec0); \
    _vec0 = *(volatile int *)&(arr)[2]; \
    GTE_CTC2(c1, _vec1); \
    GTE_CTC2(c2, _vec0); \
}


typedef struct {
    union {
        struct {
            short x;
            short y;
            short z;
            short pad;
        } s;
        unsigned int w[2];
    } pos;
    unsigned int sxy;
    unsigned short u;
    unsigned short v;
    unsigned int rgb;
    short dist[5];
    unsigned short outcode;
} ClipVert;

typedef struct {
    union {
        unsigned int tag;
        struct {
            unsigned char addr[3];
            unsigned char len;
        } hdr;
    } h;
    unsigned int rgb;
    unsigned int sxy0;
    unsigned int sxy1;
    unsigned int sxy2;
    unsigned int sxy3;
} ClipPolyF4;

typedef struct {
    unsigned int tag;
    unsigned int rgb;
    unsigned int sxy0;
    unsigned int sxy1;
    unsigned int sxy2;
} ClipPolyF3;

typedef struct {
    int before_near_z_padding[2];
    unsigned short near_z;
    unsigned short after_near_z_padding;
    int far_color[3];
    int before_geom_screen_padding[2];
    unsigned short geom_screen;
    unsigned short dqa;
    int dqb;
    int before_mv_tr_padding[11];
    int mv_tr[3];
    int mv_mat[5];
    int light_mat[5];
    int color_mat[5];
    unsigned int rgb_code;
    int pad_a0;
    unsigned short clut;
    unsigned short tpage;
    void *ot;
    unsigned char *pkt_start;
    unsigned char *pkt_head;
    unsigned char *pkt_end;
    short vert_count;
    unsigned short clip_or;
    short cross_budget;
    short pad_be;
    ClipVert **list_in;
    ClipVert **list_out;
    ClipVert *vert_pool;
    ClipVert *buf_a[15];
    ClipVert *buf_b[15];
    ClipVert verts[1];
} ClipPolyCtx;

int clip_poly_flat(ClipPolyCtx *ctx)
{
    int ret;
    int sh_n_rgb;
    void *sh_outp_vb;
    int sh_mask_va;
    void *sh_v0_tail;
    void *sh_v1_head;
    int count;
    int clip_and;
    unsigned int clip_or;
    unsigned int near_z;
    ClipVert *vp;
    ClipVert **list_ptr;
    unsigned int rem_or;
    int plane;

    __asm__ volatile (".set noreorder; lwc2 $0, 324(%0); lwc2 $1, 328(%0); .set reorder" : : "r"(ctx));
    clip_or = 0;
    clip_and = -1;
    GTE_RTPS();

    GTE_LOAD_MAT5(ctx->light_mat, 8, 9, 10, 11, 12);
    GTE_LOAD_MAT5(ctx->color_mat, 16, 17, 18, 19, 20);

    ctx->list_in = ctx->buf_a;
    list_ptr = ctx->list_in;
    count = ctx->vert_count;
    {
        unsigned char *p = ctx->pkt_start;
        near_z = ctx->near_z;
        vp = ctx->verts;
        ctx->list_out = ctx->buf_b;
        ctx->vert_pool = &ctx->verts[count];
        ctx->pkt_head = p;
        ctx->pkt_end = p;
    }

    while (count != 0) {
        int vx, vy, vz;
        int dl, dr, dt, db;
        unsigned int code;

        GTE_MFC2(9, vx);
        GTE_MFC2(10, vy);
        GTE_MFC2(11, vz);
        GTE_SWC2_V(14, vp->sxy);
        *list_ptr++ = vp;
        GTE_LLIR();

        vp->pos.s.x = vx;
        vp->pos.s.y = vy;
        vp->pos.s.z = vz;
        GTE_LOAD_V0(vp);
        GTE_MFC2(9, dl);
        GTE_MFC2(10, dr);
        vz -= near_z;
        /* kept: unused zero input triggers the dead move $25, $0 emitted before LCV0 */
        __asm__ volatile ("nop; nop; c2 0x4c6012" : : "r"(0));

        code = (unsigned int)vz >> 31;
        vp->dist[0] = vz;
        vp->dist[1] = dl;
        if (dl < 0)
            code |= 2;
        vp->dist[2] = dr;
        if (dr < 0)
            code |= 4;

        GTE_MFC2(9, dt);
        GTE_MFC2(10, db);
        __asm__ volatile (".set noreorder; lwc2 $0, %0; lwc2 $1, %1; .set reorder"
                          : : "m"(vp[1].pos.w[0]), "m"(vp[1].pos.w[1]));
        count--;
        vp++;
        GTE_RTPS();

        vp[-1].dist[3] = dt;
        if (dt < 0)
            code |= 8;
        vp[-1].dist[4] = db;
        if (db < 0)
            code |= 0x10;
        vp[-1].outcode = code;
        clip_or |= code;
        clip_and &= code;
    }

    ctx->clip_or = clip_or;
    if (clip_and != 0)
        return 0;

    GTE_SET_IDENTITY_ROT();

    rem_or = ctx->clip_or;
    plane = 0;
    sh_mask_va = 1;
    do {
        unsigned int hit;
        ClipVert **in_p;
        ClipVert **out_base;

        sh_mask_va <<= plane;
        if (rem_or == 0)
            break;
        hit = rem_or & (unsigned int)sh_mask_va;
        rem_or -= hit;
        if (hit != 0) {
            in_p = ctx->list_in;
            sh_outp_vb = ctx->list_out;
            sh_n_rgb = ctx->vert_count;
            out_base = (ClipVert **)sh_outp_vb;
            /* kept: balance global-alloc priority so out_base beats plane ($13 vs $14) */
            __asm__ ("" : : "r"(out_base), "r"(out_base));
            ctx->list_in = (ClipVert **)sh_outp_vb;
            ctx->list_out = in_p;
            in_p[sh_n_rgb] = in_p[0];
            ctx->cross_budget = 2;

            while (sh_n_rgb != 0) {
                unsigned int o0;
                unsigned int o1;
                sh_v0_tail = in_p[0];
                sh_v1_head = in_p[1];
                o0 = ((ClipVert *)sh_v0_tail)->outcode;
                o1 = ((ClipVert *)sh_v1_head)->outcode;
                o0 &= (unsigned int)sh_mask_va;
                o1 &= (unsigned int)sh_mask_va;

                if (o0 == 0) {
                    *(ClipVert **)sh_outp_vb = (ClipVert *)sh_v0_tail;
                    sh_outp_vb = (ClipVert **)sh_outp_vb + 1;
                }
                sh_n_rgb--;
                if (o0 != o1) {
                    ClipVert *new_v;
                    int d0;
                    if (o0 != 0) {
                        new_v = (ClipVert *)sh_v0_tail;
                        sh_v0_tail = sh_v1_head;
                        sh_v1_head = new_v;
                    }
                    d0 = ctx->cross_budget;
                    if (--d0 != -1) {
                        int d1;
                        unsigned int w1;
                        ctx->cross_budget = d0;
                        d0 = ((ClipVert *)sh_v0_tail)->dist[plane];
                        d1 = ((ClipVert *)sh_v1_head)->dist[plane];
                        w1 = d0 - d1;
                        if (d0 != 0) {
                            unsigned int w0;
                            int h, otz, t;
                            int ny;
                            int cm0, cm1;
                            int dt, db;
                            unsigned int ncode;

                            GTE_CTC2(26, d0);
                            GTE_CTC2(4, w1);
                            GTE_MTC2(0, 0);
                            GTE_MTC2(1, 4096);
                            w0 = ((ClipVert *)sh_v0_tail)->pos.w[0];
                            w1 = ((ClipVert *)sh_v1_head)->pos.w[0];
                            GTE_RTPS();

                            GTE_CTC2(8, w0);
                            /* kept: balance global-alloc priority so v1 beats ctx ($a3 vs $t0) */
                            __asm__ volatile ("ctc2 %0, $10" : : "r"(w1), "r"(sh_v1_head));
                            w0 &= 0xffff0000;
                            w1 &= 0xffff;
                            w0 |= w1;
                            GTE_CTC2(9, w0);
                            w0 = ((ClipVert *)sh_v0_tail)->pos.w[1];
                            w1 = ((ClipVert *)sh_v1_head)->pos.w[1];
                            GTE_CTC2_MEM(11, w0);
                            GTE_CTC2(12, w1);

                            h = ctx->geom_screen;
                            GTE_MFC2(24, otz);
                            GTE_CTC2(26, h);
                            t = otz >> 4;
                            __asm__ volatile (".set noreorder; mtc2 %0, $2; mtc2 %1, $3; .set reorder"
                                              : : "r"((4096 - t) & 0xffff), "r"(t));
                            new_v = ctx->vert_pool;
                            /* kept: anchor vert_pool load ahead of out_p++ in backward sched2 */
                            __asm__ ("" : "=r"(sh_outp_vb) : "0"(sh_outp_vb), "r"(new_v));
                            sh_outp_vb = (ClipVert **)sh_outp_vb + 1;
                            GTE_LLV1();

                            ctx->vert_pool = new_v + 1;
                            GTE_MFC2(9, d0);
                            GTE_MFC2(10, ny);
                            GTE_MFC2(11, w1);
                            new_v->pos.s.x = d0;
                            if (plane == 0)
                                w1 = ctx->near_z;
                            new_v->pos.s.y = ny;
                            new_v->pos.s.z = w1;
                            GTE_CTC2(4, 4096);
                            GTE_LOAD_V0(new_v);
                            cm0 = ctx->color_mat[0];
                            cm1 = ctx->color_mat[1];
                            GTE_RTPS();

                            GTE_LOAD_MAT5(ctx->light_mat, 8, 9, 10, 11, 12);

                            GTE_CTC2(16, cm0);
                            GTE_SWC2_NR(14, new_v->sxy);
                            GTE_CTC2(17, cm1);
                            cm0 = ctx->color_mat[2];
                            cm1 = ctx->color_mat[3];
                            GTE_LLV0();

                            GTE_CTC2_MEM(18, cm0);
                            cm0 = ctx->color_mat[4];
                            GTE_CTC2(19, cm1);
                            GTE_CTC2(20, cm0);
                            GTE_MFC2_NR(9, cm0);
                            GTE_MFC2(10, cm1);
                            out_base = ctx->list_in;
                            ((ClipVert **)sh_outp_vb)[-1] = new_v;
                            GTE_LCV0();

                            ncode = (cm0 < 0) ? 2 : 0;
                            new_v->dist[1] = cm0;
                            new_v->dist[2] = cm1;
                            if (cm1 < 0)
                                ncode |= 4;
                            GTE_MFC2(9, dt);
                            GTE_MFC2(10, db);
                            new_v->dist[3] = dt;
                            if (dt < 0)
                                ncode |= 8;
                            new_v->dist[4] = db;
                            if (db < 0)
                                ncode |= 0x10;
                            new_v->outcode = ncode;
                            sh_mask_va = 1;
                            sh_mask_va <<= plane;
                        }
                    }
                }
                in_p++;
            }

            sh_n_rgb = (ClipVert **)sh_outp_vb - out_base;
            ctx->vert_count = sh_n_rgb;
            ret = 0;
            if (sh_n_rgb < 3)
                goto restore;
        }
        plane++;
        sh_mask_va = 1;
    } while (plane < 5);

    {
        int n;
        void *last_pkt;
        unsigned int p0_sh;
        unsigned char *ot;
        unsigned int ot_next;

        sh_n_rgb = ctx->rgb_code;
        vp = (ClipVert *)ctx->pkt_start;
        sh_n_rgb |= 0x08000000;
        n = ctx->vert_count;
        sh_v1_head = ctx->list_in;
        sh_v0_tail = (ClipVert **)sh_v1_head + n - 1;
        /* kept: prevent backward sched2 from hoisting *head load above tail computation */
        __asm__ volatile ("");
        last_pkt = 0;
        sh_mask_va = (int)*(ClipVert **)sh_v1_head;
        sh_v1_head = (ClipVert **)sh_v1_head + 1;
        sh_outp_vb = *(ClipVert **)sh_v0_tail;
        sh_v0_tail = (ClipVert **)sh_v0_tail - 1;
        if ((ClipVert **)sh_v1_head < (ClipVert **)sh_v0_tail) {
            int more;
            do {
                ClipPolyF4 *q = (ClipPolyF4 *)vp;
                ClipPolyF4 *next_pkt = q + 1;
                unsigned int sxy0, sxy1, sxy2, sxy3;
                SWL_OFF((unsigned int)next_pkt << 8, q, 2);
                q->h.hdr.len = 5;
                sxy0 = ((ClipVert *)sh_mask_va)->sxy;
                sxy1 = ((ClipVert *)sh_outp_vb)->sxy;
                q->sxy0 = sxy0;
                q->sxy2 = sxy1;
                sh_mask_va = (int)*(ClipVert **)sh_v1_head;
                sh_v1_head = (ClipVert **)sh_v1_head + 1;
                sh_outp_vb = *(ClipVert **)sh_v0_tail;
                sh_v0_tail = (ClipVert **)sh_v0_tail - 1;
                sxy2 = ((ClipVert *)sh_mask_va)->sxy;
                sxy3 = ((ClipVert *)sh_outp_vb)->sxy;
                /* kept: keep last_pkt = pkt after sxy2/sxy3 loads in backward sched2 */
                __asm__ volatile ("");
                *(volatile unsigned int *)&q->sxy1 = sxy2;
                more = ((ClipVert **)sh_v1_head < (ClipVert **)sh_v0_tail);
                *(volatile unsigned int *)&q->rgb = sh_n_rgb;
                q->sxy3 = sxy3;
                last_pkt = q;
                vp = (ClipVert *)next_pkt;
            } while (more);
        }
        ctx->pkt_end = (void *)vp;
        if ((ClipVert **)sh_v1_head == (ClipVert **)sh_v0_tail) {
            ClipPolyF3 *tri = (ClipPolyF3 *)vp;
            unsigned int sxy0, sxy1;
            sh_n_rgb &= ~0x08000000;
            sxy0 = ((ClipVert *)sh_mask_va)->sxy;
            sxy1 = ((ClipVert *)sh_outp_vb)->sxy;
            tri->sxy0 = sxy0;
            tri->sxy2 = sxy1;
            sh_mask_va = (int)*(ClipVert **)sh_v1_head;
            tri->tag = 0x04000000;
            tri->rgb = sh_n_rgb;
            tri->sxy1 = ((ClipVert *)sh_mask_va)->sxy;
            last_pkt = tri;
            ctx->pkt_end = (void *)((ClipPolyF3 *)last_pkt + 1);
        }
        p0_sh = (unsigned int)ctx->pkt_start << 8;
        ot = ctx->ot;
        LWL_OFF(ot_next, ot, 2);
        SWL_OFF(p0_sh, ot, 2);
        SWL_OFF(ot_next, last_pkt, 2);
        ret = 1;
    }

restore:
    {
        int d0 = ctx->dqa;
        int d1 = ctx->dqb;
        int tr0, tr1;
        GTE_CTC2_MEM(27, d0);
        GTE_CTC2(28, d1);
        GTE_LOAD_VEC3(ctx->far_color, 21, 22, 23);
        tr0 = ctx->mv_tr[0];
        tr1 = ctx->mv_tr[1];
        GTE_CTC2_MEM(5, tr0);
        tr0 = ctx->mv_tr[2];
        GTE_CTC2(6, tr1);
        GTE_CTC2(7, tr0);
        GTE_LOAD_MAT5(ctx->mv_mat, 0, 1, 2, 3, 4);
    }
    return ret;
}
