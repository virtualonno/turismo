/* View-frustum polygon clipping and flat-textured GPU packet emission. */
#include "gt_render.h"

typedef struct {
    unsigned int tag;
    unsigned int rgb;
    unsigned int sxy0;
    unsigned char u0, v0;
    unsigned short clut;
    unsigned int sxy1;
    unsigned char u1, v1;
    unsigned short tpage;
    unsigned int sxy2;
    unsigned char u2, v2;
    unsigned short uv2_pad;
    unsigned int sxy3;
    unsigned char u3, v3;
    unsigned short uv3_pad;
} ClipPolyFT4;

typedef struct {
    unsigned int tag;
    unsigned int rgb;
    unsigned int sxy0;
    unsigned char u0, v0;
    unsigned short clut;
    unsigned int sxy1;
    unsigned char u1, v1;
    unsigned short tpage;
    unsigned int sxy2;
    unsigned char u2, v2;
    unsigned short uv2_pad;
} ClipPolyFT3;

#include "clip_poly_ctx.h"

int clip_poly_ft(ClipPolyCtx *ctx)
{
    int ret;
    int count;
    int clip_and;
    unsigned int clip_or;
    unsigned int near_z;
    FrustumClipVert *vp;
    FrustumClipVert **list_ptr;
    unsigned char *pkt;
    unsigned int rem_or;
    int plane;
    unsigned int mask;

    __asm__ volatile (".set noreorder; lwc2 $0, %0; lwc2 $1, %1; .set reorder"
                      : : "m"(ctx->verts[0].pos.w[0]), "m"(ctx->verts[0].pos.w[1]));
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
    mask = 1;
    do {
        unsigned int hit;
        FrustumClipVert **in_p;
        FrustumClipVert **out_p;
        FrustumClipVert **out_base;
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
                FrustumClipVert *vert0 = in_p[0];
                FrustumClipVert *vert1 = in_p[1];
                unsigned int o0 = vert0->outcode;
                unsigned int o1 = vert1->outcode;
                o0 &= mask;
                o1 &= mask;

                if (o0 == 0)
                    *out_p++ = vert0;
                n--;
                if (o0 != o1) {
                    FrustumClipVert *new_v;
                    int budget;
                    if (o0 != 0) {
                        new_v = vert0;
                        vert0 = vert1;
                        vert1 = new_v;
                    }
                    budget = ctx->cross_budget;
                    if (--budget != -1) {
                        int d0, d1, diff;
                        ctx->cross_budget = budget;
                        d0 = vert0->dist[plane];
                        d1 = vert1->dist[plane];
                        diff = d0 - d1;
                        if (d0 != 0) {
                            unsigned int w0, w1;
                            int h, otz, t;
                            int ny, nz;
                            int dt, db;
                            unsigned int ncode;

                            GTE_CTC2(26, d0);
                            GTE_CTC2(4, diff);
                            GTE_MTC2(0, 0);
                            GTE_MTC2(1, 4096);
                            w0 = vert0->pos.w[0];
                            w1 = vert1->pos.w[0];
                            GTE_RTPS();

                            GTE_CTC2(8, w0);
                            GTE_CTC2(10, w1);
                            w0 &= 0xffff0000;
                            w1 &= 0xffff;
                            w0 |= w1;
                            GTE_CTC2(9, w0);
                            w0 = vert0->pos.w[1];
                            w1 = vert1->pos.w[1];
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
                            __asm__ ("" : "=r"(out_p) : "0"(out_p), "r"(new_v));
                            out_p++;
                            GTE_LLV1();

                            ctx->vert_pool = new_v + 1;
                            /* kept: balance global-alloc weights for new_v ($5) */
                            {
                                unsigned int u0 = vert0->uv.s.u;
                                unsigned int vv0 = vert0->uv.s.v;
                                GTE_CTC2(16, u0);
                                u0 = vert1->uv.s.u;
                                GTE_CTC2(19, vv0);
                                vv0 = vert1->uv.s.v;
                                GTE_CTC2(17, u0);
                                GTE_CTC2(20, vv0);
                            }
                            GTE_MFC2_NR(9, d0);
                            GTE_MFC2(10, ny);
                            GTE_MFC2(11, nz);
                            new_v->pos.s.x = d0;
                            if (plane == 0)
                                nz = ctx->near_z;
                            GTE_LCV1();
                            new_v->pos.s.y = ny;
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
                            d1 = ctx->color_mat[0];
                            mask = ctx->color_mat[1];
                            GTE_RTPS();

                            GTE_LOAD_MAT5(ctx->light_mat, 8, 9, 10, 11, 12);

                            GTE_CTC2(16, d1);
                            GTE_SWC2_NR(14, new_v->sxy);
                            GTE_CTC2(17, mask);
                            d1 = ctx->color_mat[2];
                            mask = ctx->color_mat[3];
                            GTE_LLV0();

                            GTE_CTC2_MEM(18, d1);
                            d1 = ctx->color_mat[4];
                            GTE_CTC2(19, mask);
                            GTE_CTC2(20, d1);
                            GTE_MFC2_NR(9, d1);
                            GTE_MFC2(10, mask);
                            out_base = ctx->list_in;
                            out_p[-1] = new_v;
                            GTE_LCV0();

                            ncode = (d1 < 0) ? 2 : 0;
                            new_v->dist[1] = d1;
                            new_v->dist[2] = mask;
                            if ((int)mask < 0)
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
        unsigned int rgb_code;
        unsigned short tpage;
        unsigned short clut;
        int n;
        FrustumClipVert **head;
        FrustumClipVert **tail;
        FrustumClipVert *va;
        FrustumClipVert *vb;
        unsigned char *last_pkt;
        unsigned int p0_sh;
        unsigned char *ot;
        unsigned int ot_next;

        rgb_code = ctx->color.w;
        pkt = ctx->pkt_start;
        clut = ctx->clut;
        tpage = ctx->tpage;
        rgb_code |= 0x08000000;
        n = ctx->vert_count;
        head = ctx->list_in;
        tail = head + n - 1;
        /* kept: prevent backward sched2 from hoisting *head load above tail computation */
        __asm__ volatile ("");
        last_pkt = 0;
        va = *head++;
        vb = *tail--;
        if (head < tail) {
            do {
                ClipPolyFT4 *q = (ClipPolyFT4 *)pkt;
                unsigned char *next_pkt = pkt + sizeof(ClipPolyFT4);
                SWL_OFF((unsigned int)next_pkt << 8, pkt, 2);
                pkt[3] = 9;
                {
                    unsigned int s = va->sxy;
                    unsigned int uv;
                    uv = va->uv.w;
                    q->sxy0 = s;
                    /* kept: prevents GCC 2.7.2 sched2 from reordering shift/compare across branch or store. */
                    __asm__ volatile ("");
                    uv >>= 7;
                    q->u0 = uv;
                    q->v0 = uv >> 16;
                }
                {
                    unsigned int s = vb->sxy;
                    unsigned int uv;
                    uv = vb->uv.w;
                    q->sxy2 = s;
                    /* kept: prevents GCC 2.7.2 sched2 from reordering shift/compare across branch or store. */
                    __asm__ volatile ("");
                    uv >>= 7;
                    q->u2 = uv;
                    q->v2 = uv >> 16;
                }
                va = *head++;
                vb = *tail--;
                {
                    unsigned int s = va->sxy;
                    unsigned int uv;
                    /* kept: pins instruction order across GTE/packet boundary in GCC 2.7.2 sched2. */
                    __asm__ volatile ("");
                    uv = va->uv.w;
                    q->sxy1 = s;
                    /* kept: prevents GCC 2.7.2 sched2 from reordering shift/compare across branch or store. */
                    __asm__ volatile ("");
                    uv >>= 7;
                    q->u1 = uv;
                    q->v1 = uv >> 16;
                }
                {
                    unsigned int s = vb->sxy;
                    unsigned int uv;
                    uv = vb->uv.w;
                    q->sxy3 = s;
                    /* kept: prevents GCC 2.7.2 sched2 from reordering shift/compare across branch or store. */
                    __asm__ volatile ("");
                    uv >>= 7;
                    q->u3 = uv;
                    uv >>= 16;
                    q->v3 = uv;
                }
                q->rgb = rgb_code;
                q->clut = clut;
                q->tpage = tpage;
                last_pkt = pkt;
                pkt = next_pkt;
            } while (head < tail);
        }
        ctx->pkt_end = pkt;
        if (head == tail) {
            ClipPolyFT3 *tri = (ClipPolyFT3 *)pkt;
            rgb_code &= ~0x08000000;
            {
                unsigned int s = va->sxy;
                unsigned int uv;
                uv = va->uv.w;
                tri->sxy0 = s;
                /* kept: prevents GCC 2.7.2 sched2 from reordering shift/compare across branch or store. */
                __asm__ volatile ("");
                uv >>= 7;
                tri->u0 = uv;
                tri->v0 = uv >> 16;
            }
            {
                unsigned int s = vb->sxy;
                unsigned int uv;
                uv = vb->uv.w;
                tri->sxy2 = s;
                /* kept: prevents GCC 2.7.2 sched2 from reordering shift/compare across branch or store. */
                __asm__ volatile ("");
                uv >>= 7;
                tri->u2 = uv;
                tri->v2 = uv >> 16;
            }
            va = *head;
            tri->tag = 0x07000000;
            tri->rgb = rgb_code;
            tri->clut = clut;
            tri->tpage = tpage;
            {
                unsigned int s = va->sxy;
                unsigned int uv;
                uv = va->uv.w;
                tri->sxy1 = s;
                /* kept: prevents GCC 2.7.2 sched2 from reordering shift/compare across branch or store. */
                __asm__ volatile ("");
                uv >>= 7;
                tri->u1 = uv;
                uv >>= 16;
                tri->v1 = uv;
            }
            last_pkt = pkt;
            ctx->pkt_end = last_pkt + sizeof(ClipPolyFT3);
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
