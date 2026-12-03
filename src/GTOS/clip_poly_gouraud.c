/* View-frustum polygon clipping and Gouraud / Gouraud-textured GPU packet emission. */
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
    union {
        struct {
            unsigned short u;
            unsigned short v;
        } s;
        unsigned int w;
    } uv;
    union {
        unsigned int w;
        struct {
            unsigned char r;
            unsigned char g;
            unsigned char b;
            unsigned char code;
        } c;
    } rgb;
    short dist[5];
    unsigned short outcode;
} ClipVert;

typedef struct {
    unsigned int tag;
    unsigned int rgb0;
    unsigned int sxy0;
    unsigned int rgb1;
    unsigned int sxy1;
    unsigned int rgb2;
    unsigned int sxy2;
    unsigned int rgb3;
    unsigned int sxy3;
} ClipPolyG4;

typedef struct {
    unsigned int tag;
    unsigned int rgb0;
    unsigned int sxy0;
    unsigned int rgb1;
    unsigned int sxy1;
    unsigned int rgb2;
    unsigned int sxy2;
} ClipPolyG3;

typedef struct {
    unsigned int tag;
    unsigned int rgb0;
    unsigned int sxy0;
    unsigned char u0, v0;
    unsigned short clut;
    unsigned int rgb1;
    unsigned int sxy1;
    unsigned char u1, v1;
    unsigned short tpage;
    unsigned int rgb2;
    unsigned int sxy2;
    unsigned char u2, v2;
    unsigned short uv2_pad;
    unsigned int rgb3;
    unsigned int sxy3;
    unsigned char u3, v3;
    unsigned short uv3_pad;
} ClipPolyGT4;

typedef struct {
    unsigned int tag;
    unsigned int rgb0;
    unsigned int sxy0;
    unsigned char u0, v0;
    unsigned short clut;
    unsigned int rgb1;
    unsigned int sxy1;
    unsigned char u1, v1;
    unsigned short tpage;
    unsigned int rgb2;
    unsigned int sxy2;
    unsigned char u2, v2;
    unsigned short uv2_pad;
} ClipPolyGT3;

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
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char code;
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

int clip_poly_g(ClipPolyCtx *ctx)
{
    int sh_n_code;
    void *sh_v1_head;
    int sh_dr_tail;
    int sh_code_cm0;
    int ret;
    int count;
    int clip_and;
    unsigned int clip_or;
    unsigned int near_z;
    ClipVert *vp;
    ClipVert **list_ptr;
    unsigned char *pkt;
    unsigned int rem_or;
    int plane;
    unsigned int mask;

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
        int dl, dt, db;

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
        GTE_MFC2(10, sh_dr_tail);
        vz -= near_z;
        /* kept: unused zero input triggers the dead move $25, $0 emitted before LCV0 */
        __asm__ volatile ("nop; nop; c2 0x4c6012" : : "r"(0));

        sh_code_cm0 = (unsigned int)vz >> 31;
        vp->dist[0] = vz;
        vp->dist[1] = dl;
        if (dl < 0)
            sh_code_cm0 |= 2;
        vp->dist[2] = sh_dr_tail;
        if (sh_dr_tail < 0)
            sh_code_cm0 |= 4;

        GTE_MFC2(9, dt);
        GTE_MFC2(10, db);
        __asm__ volatile (".set noreorder; lwc2 $0, %0; lwc2 $1, %1; .set reorder"
                          : : "m"(vp[1].pos.w[0]), "m"(vp[1].pos.w[1]));
        count--;
        vp++;
        GTE_RTPS();

        vp[-1].dist[3] = dt;
        if (dt < 0)
            sh_code_cm0 |= 8;
        vp[-1].dist[4] = db;
        if (db < 0)
            sh_code_cm0 |= 0x10;
        vp[-1].outcode = sh_code_cm0;
        clip_or |= sh_code_cm0;
        clip_and &= sh_code_cm0;
    }

    ctx->clip_or = clip_or;
    if (clip_and != 0)
        return 0;

    GTE_SET_IDENTITY_ROT();

    rem_or = ctx->clip_or;
    plane = 0;
    mask = 1;
    do {
        unsigned int hit;
        ClipVert **in_p;
        ClipVert **out_p;
        ClipVert **out_base;

        mask <<= plane;
        if (rem_or == 0)
            break;
        hit = rem_or & mask;
        rem_or -= hit;
        if (hit != 0) {
            in_p = ctx->list_in;
            out_p = ctx->list_out;
            sh_n_code = ctx->vert_count;
            out_base = out_p;
            /* kept: balance global-alloc priority so out_base beats plane ($13 vs $14) */
            __asm__ ("" : : "r"(out_base), "r"(out_base), "r"(out_base));
            ctx->list_in = out_p;
            ctx->list_out = in_p;
            in_p[sh_n_code] = in_p[0];
            ctx->cross_budget = 2;

            while (sh_n_code != 0) {
                ClipVert *v0 = in_p[0];
                unsigned int o0;
                unsigned int o1;
                sh_v1_head = in_p[1];
                o0 = v0->outcode;
                o1 = ((ClipVert *)sh_v1_head)->outcode;
                o0 &= mask;
                o1 &= mask;

                if (o0 == 0)
                    *out_p++ = v0;
                sh_n_code--;
                if (o0 != o1) {
                    ClipVert *new_v;
                    int d0;
                    if (o0 != 0) {
                        new_v = v0;
                        v0 = (ClipVert *)sh_v1_head;
                        sh_v1_head = new_v;
                    }
                    d0 = ctx->cross_budget;
                    if (--d0 != -1) {
                        int diff;
                        ctx->cross_budget = d0;
                        d0 = v0->dist[plane];
                        vp = (ClipVert *)(int)((ClipVert *)sh_v1_head)->dist[plane];
                        diff = d0 - (int)vp;
                        if (d0 != 0) {
                            int w0;
                            int h, nz;
                            int db;
                            unsigned int ncode;

                            GTE_CTC2(26, d0);
                            GTE_CTC2(4, diff);
                            GTE_MTC2(0, 0);
                            GTE_MTC2(1, 4096);
                            w0 = v0->pos.w[0];
                            sh_code_cm0 = ((ClipVert *)sh_v1_head)->pos.w[0];
                            GTE_RTPS();

                            GTE_CTC2(8, w0);
                            GTE_CTC2(10, sh_code_cm0);
                            w0 &= 0xffff0000;
                            sh_code_cm0 &= 0xffff;
                            w0 |= sh_code_cm0;
                            GTE_CTC2(9, w0);
                            w0 = v0->pos.w[1];
                            sh_code_cm0 = ((ClipVert *)sh_v1_head)->pos.w[1];
                            GTE_CTC2_MEM(11, w0);
                            GTE_CTC2(12, sh_code_cm0);

                            h = ctx->geom_screen;
                            GTE_MFC2(24, sh_code_cm0);
                            GTE_CTC2(26, h);
                            sh_code_cm0 >>= 4;
                            {
                                int vxy1 = (4096 - sh_code_cm0) & 0xffff;
                                w0 = sh_code_cm0;
                                __asm__ volatile (".set noreorder; mtc2 %1, $2; mtc2 %0, $3; .set reorder"
                                                  : "=r"(w0) : "r"(vxy1), "0"(w0));
                            }
                            new_v = ctx->vert_pool;
                            /* kept: anchor vert_pool load ahead of out_p++ in backward sched2 */
                            __asm__ ("" : "=r"(out_p) : "0"(out_p), "r"(new_v));
                            out_p++;
                            GTE_LLV1();

                            ctx->vert_pool = new_v + 1;
                            GTE_MFC2(9, w0);
                            GTE_MFC2(10, vp);
                            GTE_MFC2(11, nz);
                            GTE_MTC2(8, sh_code_cm0);
                            new_v->pos.s.x = w0;
                            if (plane == 0)
                                nz = ctx->near_z;
                            new_v->pos.s.y = (int)vp;
                            new_v->pos.s.z = nz;
                            GTE_CTC2(4, 4096);
                            GTE_LOAD_V0(new_v);
                            sh_code_cm0 = ctx->color_mat[0];
                            vp = (ClipVert *)ctx->color_mat[1];
                            GTE_RTPS();

                            GTE_LOAD_MAT5(ctx->light_mat, 8, 9, 10, 11, 12);

                            GTE_CTC2(16, sh_code_cm0);
                            GTE_SWC2_NR(14, new_v->sxy);
                            GTE_CTC2(17, vp);
                            sh_code_cm0 = ctx->color_mat[2];
                            vp = (ClipVert *)ctx->color_mat[3];
                            GTE_LLV0();

                            GTE_CTC2_MEM(18, sh_code_cm0);
                            sh_code_cm0 = ctx->color_mat[4];
                            GTE_CTC2(19, vp);
                            GTE_CTC2(20, sh_code_cm0);
                            GTE_MFC2_NR(9, sh_code_cm0);
                            GTE_MFC2(10, vp);
                            out_base = ctx->list_in;
                            out_p[-1] = new_v;
                            GTE_LCV0();

                            GTE_LWC2(6, ((ClipVert *)sh_v1_head)->rgb.w);
                            {
                                int r = v0->rgb.c.r;
                                int g = v0->rgb.c.g;
                                GTE_CTC2(21, r << 4);
                                g <<= 4;
                                r = v0->rgb.c.b;
                                GTE_CTC2(22, g);
                                r <<= 4;
                                GTE_CTC2(23, r);
                            }
                            GTE_MFC2_NR(9, w0);
                            GTE_MFC2(10, db);
                            ncode = (sh_code_cm0 < 0) ? 2 : 0;
                            GTE_DPCS();

                            new_v->dist[1] = sh_code_cm0;
                            new_v->dist[2] = (int)vp;
                            if ((int)vp < 0)
                                ncode |= 4;
                            new_v->dist[3] = w0;
                            if (w0 < 0)
                                ncode |= 8;
                            new_v->dist[4] = db;
                            if (db < 0)
                                ncode |= 0x10;
                            new_v->outcode = ncode;
                            GTE_SWC2_V(22, new_v->rgb.w);
                            mask = 1;
                            mask <<= plane;
                        }
                    }
                }
                in_p++;
            }

            sh_n_code = out_p - out_base;
            ctx->vert_count = sh_n_code;
            ret = 0;
            if (sh_n_code < 3)
                goto restore;
        }
        plane++;
        mask = 1;
    } while (plane < 5);

    {
        int n;
        ClipVert *va;
        ClipVert *vb;
        unsigned char *last_pkt;
        unsigned int p0_sh;
        unsigned char *ot;
        unsigned int ot_next;

        sh_n_code = ctx->code;
        pkt = ctx->pkt_start;
        n = ctx->vert_count;
        sh_n_code |= 8;
        /* kept: prevent backward sched2 from hoisting list_in load above vert_count */
        __asm__ volatile ("");
        sh_v1_head = ctx->list_in;
        last_pkt = 0;
        sh_dr_tail = (int)((ClipVert **)sh_v1_head + n - 1);
        va = *(ClipVert **)sh_v1_head;
        sh_v1_head = (ClipVert **)sh_v1_head + 1;
        vb = *(ClipVert **)sh_dr_tail;
        sh_dr_tail = (int)((ClipVert **)sh_dr_tail - 1);
        if ((ClipVert **)sh_v1_head < (ClipVert **)sh_dr_tail) {
            int more;
            do {
                ClipPolyG4 *q = (ClipPolyG4 *)pkt;
                unsigned char *next_pkt = pkt + sizeof(ClipPolyG4);
                SWL_OFF((unsigned int)next_pkt << 8, pkt, 2);
                pkt[3] = 8;
                {
                    unsigned int c = va->rgb.w;
                    unsigned int s = va->sxy;
                    q->rgb0 = c;
                    q->sxy0 = s;
                }
                {
                    unsigned int c = vb->rgb.w;
                    unsigned int s = vb->sxy;
                    q->rgb2 = c;
                    q->sxy2 = s;
                }
                va = *(ClipVert **)sh_v1_head;
                sh_v1_head = (ClipVert **)sh_v1_head + 1;
                vb = *(ClipVert **)sh_dr_tail;
                sh_dr_tail = (int)((ClipVert **)sh_dr_tail - 1);
                /* kept: prevent backward sched2 from sinking head++/tail-- below va loads */
                __asm__ volatile ("");
                {
                    unsigned int c = *(volatile unsigned int *)&va->rgb.w;
                    unsigned int s = *(volatile unsigned int *)&va->sxy;
                    q->rgb1 = c;
                    q->sxy1 = s;
                }
                {
                    unsigned int c = vb->rgb.w;
                    unsigned int s = vb->sxy;
                    *(volatile unsigned int *)&q->rgb3 = c;
                    more = ((ClipVert **)sh_v1_head < (ClipVert **)sh_dr_tail);
                    *(volatile unsigned char *)&pkt[7] = sh_n_code;
                    q->sxy3 = s;
                }
                last_pkt = pkt;
                pkt = next_pkt;
            } while (more);
        }
        ctx->pkt_end = pkt;
        if ((ClipVert **)sh_v1_head == (ClipVert **)sh_dr_tail) {
            ClipPolyG3 *tri = (ClipPolyG3 *)pkt;
            sh_n_code &= 0xfff7;
            /* kept: keep andi ahead of triangle vertex loads in backward sched2 */
            __asm__ volatile ("");
            {
                unsigned int c = va->rgb.w;
                unsigned int s = va->sxy;
                tri->rgb0 = c;
                tri->sxy0 = s;
            }
            {
                unsigned int c = vb->rgb.w;
                unsigned int s = vb->sxy;
                tri->rgb2 = c;
                tri->sxy2 = s;
            }
            va = *(ClipVert **)sh_v1_head;
            tri->tag = 0x06000000;
            pkt[7] = sh_n_code;
            {
                unsigned int c = va->rgb.w;
                unsigned int s = va->sxy;
                tri->rgb1 = c;
                tri->sxy1 = s;
            }
            last_pkt = pkt;
            ctx->pkt_end = last_pkt + sizeof(ClipPolyG3);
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

int clip_poly_gt(ClipPolyCtx *ctx)
{
    int sh_code_cm0;
    int ret;
    int count;
    int clip_and;
    unsigned int clip_or;
    unsigned int near_z;
    ClipVert *vp;
    ClipVert **list_ptr;
    unsigned char *pkt;
    unsigned int rem_or;
    int plane;
    unsigned int mask;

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

        sh_code_cm0 = (unsigned int)vz >> 31;
        vp->dist[0] = vz;
        vp->dist[1] = dl;
        if (dl < 0)
            sh_code_cm0 |= 2;
        vp->dist[2] = dr;
        if (dr < 0)
            sh_code_cm0 |= 4;

        GTE_MFC2(9, dt);
        GTE_MFC2(10, db);
        __asm__ volatile (".set noreorder; lwc2 $0, %0; lwc2 $1, %1; .set reorder"
                          : : "m"(vp[1].pos.w[0]), "m"(vp[1].pos.w[1]));
        count--;
        vp++;
        GTE_RTPS();

        vp[-1].dist[3] = dt;
        if (dt < 0)
            sh_code_cm0 |= 8;
        vp[-1].dist[4] = db;
        if (db < 0)
            sh_code_cm0 |= 0x10;
        vp[-1].outcode = sh_code_cm0;
        clip_or |= sh_code_cm0;
        clip_and &= sh_code_cm0;
    }

    ctx->clip_or = clip_or;
    if (clip_and != 0)
        return 0;

    GTE_SET_IDENTITY_ROT();

    rem_or = ctx->clip_or;
    plane = 0;
    mask = 1;
    do {
        unsigned int hit;
        ClipVert **in_p;
        ClipVert **out_p;
        ClipVert **out_base;
        int n;

        mask <<= plane;
        if (rem_or == 0)
            break;
        hit = rem_or & mask;
        rem_or -= hit;
        if (hit != 0) {
            in_p = ctx->list_in;
            out_p = ctx->list_out;
            n = ctx->vert_count;
            out_base = out_p;
            /* kept: balance global-alloc priority so out_base beats plane ($13 vs $14) */
            __asm__ ("" : : "r"(out_base), "r"(out_base));
            ctx->list_in = out_p;
            ctx->list_out = in_p;
            in_p[n] = in_p[0];
            ctx->cross_budget = 2;

            while (n != 0) {
                ClipVert *v0 = in_p[0];
                ClipVert *v1 = in_p[1];
                unsigned int o0 = v0->outcode;
                unsigned int o1 = v1->outcode;
                o0 &= mask;
                o1 &= mask;

                if (o0 == 0)
                    *out_p++ = v0;
                n--;
                if (o0 != o1) {
                    ClipVert *new_v;
                    int d0;
                    if (o0 != 0) {
                        new_v = v0;
                        v0 = v1;
                        v1 = new_v;
                    }
                    d0 = ctx->cross_budget;
                    if (--d0 != -1) {
                        int diff;
                        ctx->cross_budget = d0;
                        d0 = v0->dist[plane];
                        vp = (ClipVert *)(int)v1->dist[plane];
                        diff = d0 - (int)vp;
                        if (d0 != 0) {
                            int w0;
                            int h, nz;
                            int db;
                            unsigned int ncode;

                            GTE_CTC2(26, d0);
                            GTE_CTC2(4, diff);
                            GTE_MTC2(0, 0);
                            GTE_MTC2(1, 4096);
                            w0 = v0->pos.w[0];
                            sh_code_cm0 = v1->pos.w[0];
                            GTE_RTPS();

                            GTE_CTC2(8, w0);
                            GTE_CTC2(10, sh_code_cm0);
                            w0 &= 0xffff0000;
                            sh_code_cm0 &= 0xffff;
                            w0 |= sh_code_cm0;
                            GTE_CTC2(9, w0);
                            w0 = v0->pos.w[1];
                            sh_code_cm0 = v1->pos.w[1];
                            GTE_CTC2_MEM(11, w0);
                            GTE_CTC2(12, sh_code_cm0);

                            h = ctx->geom_screen;
                            GTE_MFC2(24, sh_code_cm0);
                            GTE_CTC2(26, h);
                            sh_code_cm0 >>= 4;
                            {
                                int vxy1 = (4096 - sh_code_cm0) & 0xffff;
                                w0 = sh_code_cm0;
                                __asm__ volatile (".set noreorder; mtc2 %1, $2; mtc2 %0, $3; .set reorder"
                                                  : "=r"(w0) : "r"(vxy1), "0"(w0));
                            }
                            new_v = ctx->vert_pool;
                            /* kept: anchor vert_pool load ahead of out_p++ in backward sched2 */
                            __asm__ ("" : "=r"(out_p) : "0"(out_p), "r"(new_v));
                            out_p++;
                            GTE_LLV1();

                            ctx->vert_pool = new_v + 1;
                            {
                                unsigned int u0 = v0->uv.s.u;
                                unsigned int vv0 = v0->uv.s.v;
                                GTE_CTC2(16, u0);
                                u0 = v1->uv.s.u;
                                GTE_CTC2(19, vv0);
                                vv0 = v1->uv.s.v;
                                GTE_CTC2(17, u0);
                                GTE_CTC2(20, vv0);
                            }
                            GTE_MFC2_NR(9, w0);
                            GTE_MFC2(10, vp);
                            GTE_MFC2(11, nz);
                            GTE_MTC2(8, sh_code_cm0);
                            new_v->pos.s.x = w0;
                            if (plane == 0)
                                nz = ctx->near_z;
                            GTE_LCV1();
                            new_v->pos.s.y = (int)vp;
                            new_v->pos.s.z = nz;
                            GTE_CTC2(4, 4096);
                            GTE_LOAD_V0(new_v);
                            {
                                int nu, nv;
                                GTE_MFC2(9, nu);
                                GTE_MFC2(11, nv);
                                new_v->uv.s.u = nu;
                                new_v->uv.s.v = nv;
                            }
                            sh_code_cm0 = ctx->color_mat[0];
                            vp = (ClipVert *)ctx->color_mat[1];
                            GTE_RTPS();

                            GTE_LOAD_MAT5(ctx->light_mat, 8, 9, 10, 11, 12);

                            GTE_CTC2(16, sh_code_cm0);
                            GTE_SWC2_NR(14, new_v->sxy);
                            GTE_CTC2(17, vp);
                            sh_code_cm0 = ctx->color_mat[2];
                            vp = (ClipVert *)ctx->color_mat[3];
                            GTE_LLV0();

                            GTE_CTC2_MEM(18, sh_code_cm0);
                            sh_code_cm0 = ctx->color_mat[4];
                            GTE_CTC2(19, vp);
                            GTE_CTC2(20, sh_code_cm0);
                            GTE_MFC2_NR(9, sh_code_cm0);
                            GTE_MFC2(10, vp);
                            out_base = ctx->list_in;
                            out_p[-1] = new_v;
                            GTE_LCV0();

                            GTE_LWC2(6, v1->rgb.w);
                            {
                                int r = v0->rgb.c.r;
                                int g = v0->rgb.c.g;
                                r <<= 4;
                                GTE_CTC2(21, r);
                                g <<= 4;
                                r = v0->rgb.c.b;
                                GTE_CTC2(22, g);
                                r <<= 4;
                                GTE_CTC2(23, r);
                            }
                            GTE_MFC2_NR(9, w0);
                            GTE_MFC2(10, db);
                            ncode = (sh_code_cm0 < 0) ? 2 : 0;
                            GTE_DPCS();

                            new_v->dist[1] = sh_code_cm0;
                            new_v->dist[2] = (int)vp;
                            if ((int)vp < 0)
                                ncode |= 4;
                            new_v->dist[3] = w0;
                            if (w0 < 0)
                                ncode |= 8;
                            new_v->dist[4] = db;
                            if (db < 0)
                                ncode |= 0x10;
                            new_v->outcode = ncode;
                            GTE_SWC2_V(22, new_v->rgb.w);
                            mask = 1;
                            mask <<= plane;
                        }
                    }
                }
                in_p++;
            }

            n = out_p - out_base;
            ctx->vert_count = n;
            ret = 0;
            if (n < 3)
                goto restore;
        }
        plane++;
        mask = 1;
    } while (plane < 5);

    {
        unsigned int poly_code;
        unsigned short tpage;
        unsigned short clut;
        int n;
        ClipVert **head;
        ClipVert **tail;
        ClipVert *va;
        ClipVert *vb;
        unsigned char *last_pkt;
        unsigned int p0_sh;
        unsigned char *ot;
        unsigned int ot_next;

        poly_code = ctx->code;
        pkt = ctx->pkt_start;
        clut = ctx->clut;
        tpage = ctx->tpage;
        n = ctx->vert_count;
        poly_code |= 8;
        /* kept: prevent backward sched2 from hoisting list_in load above vert_count */
        __asm__ volatile ("");
        head = ctx->list_in;
        last_pkt = 0;
        tail = head + n - 1;
        va = *head++;
        vb = *tail--;
        if (head < tail) {
            do {
                ClipPolyGT4 *q = (ClipPolyGT4 *)pkt;
                unsigned char *next_pkt = pkt + sizeof(ClipPolyGT4);
                unsigned int c;
                SWL_OFF((unsigned int)next_pkt << 8, pkt, 2);
                pkt[3] = 12;
                {
                    unsigned int s;
                    c = va->rgb.w;
                    s = va->sxy;
                    q->rgb0 = c;
                    c = va->uv.w;
                    q->sxy0 = s;
                    c >>= 7;
                    q->u0 = c;
                    c >>= 16;
                    q->v0 = c;
                }
                {
                    unsigned int s;
                    c = vb->rgb.w;
                    s = vb->sxy;
                    q->rgb2 = c;
                    c = vb->uv.w;
                    q->sxy2 = s;
                    c >>= 7;
                    q->u2 = c;
                    c >>= 16;
                    q->v2 = c;
                }
                va = *head++;
                vb = *tail--;
                {
                    unsigned int s;
                    c = va->rgb.w;
                    /* kept: keep rgb1 load ahead of sxy1 in backward sched2 */
                    __asm__ volatile ("");
                    s = va->sxy;
                    q->rgb1 = c;
                    c = va->uv.w;
                    q->sxy1 = s;
                    c >>= 7;
                    q->u1 = c;
                    c >>= 16;
                    q->v1 = c;
                }
                {
                    unsigned int s;
                    c = vb->rgb.w;
                    s = vb->sxy;
                    q->rgb3 = c;
                    c = vb->uv.w;
                    q->sxy3 = s;
                    c >>= 7;
                    q->u3 = c;
                    c >>= 16;
                    /* kept: keep last_pkt = pkt and code/clut/tpage stores after uv shift */
                    __asm__ volatile ("");
                    q->v3 = c;
                }
                pkt[7] = poly_code;
                q->clut = clut;
                q->tpage = tpage;
                last_pkt = pkt;
                pkt = next_pkt;
            } while (head < tail);
        }
        ctx->pkt_end = pkt;
        if (head == tail) {
            ClipPolyGT3 *tri = (ClipPolyGT3 *)pkt;
            unsigned int c;
            poly_code &= 0xfff7;
            /* kept: keep andi ahead of triangle vertex loads in backward sched2 */
            __asm__ volatile ("");
            {
                unsigned int s;
                c = va->rgb.w;
                s = va->sxy;
                tri->rgb0 = c;
                c = va->uv.w;
                tri->sxy0 = s;
                c >>= 7;
                tri->u0 = c;
                c >>= 16;
                tri->v0 = c;
            }
            {
                unsigned int s;
                c = vb->rgb.w;
                s = vb->sxy;
                tri->rgb2 = c;
                c = vb->uv.w;
                tri->sxy2 = s;
                c >>= 7;
                tri->u2 = c;
                c >>= 16;
                tri->v2 = c;
            }
            va = *head;
            tri->tag = 0x09000000;
            pkt[7] = poly_code;
            tri->clut = clut;
            tri->tpage = tpage;
            {
                unsigned int s;
                c = va->rgb.w;
                s = va->sxy;
                tri->rgb1 = c;
                c = va->uv.w;
                tri->sxy1 = s;
                c >>= 7;
                tri->u1 = c;
                c >>= 16;
                __asm__ volatile ("");
                tri->v1 = c;
            }
            last_pkt = pkt;
            ctx->pkt_end = last_pkt + sizeof(ClipPolyGT3);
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
