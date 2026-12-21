/* View-frustum polygon clipping and flat-shaded GPU packet emission. */
#include "gt_render.h"

#include "gt_mesh_render.h"

#include "clip_poly_ctx.h"

int clip_poly_flat(ClipPolyCtx *ctx)
{
    int ret;
    int sh_n_rgb;
    unsigned int mask;
    int count;
    int clip_and;
    unsigned int clip_or;
    unsigned int near_z;
    FrustumClipVert *vp;
    FrustumClipVert **list_ptr;
    unsigned int rem_or;
    int plane;
    FrustumClipVert **v0_tail;
    FrustumClipVert **v1_head;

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
        /* kept: empty zero-input barrier triggers the dead move $25, $0 emitted before LCV0 */
        __asm__ volatile ("" : : "r"(0));
        GTE_LCV0();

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

        mask <<= plane;
        if (rem_or == 0)
            break;
        hit = rem_or & mask;
        rem_or -= hit;
        if (hit != 0) {
            in_p = ctx->list_in;
            out_p = ctx->list_out;
            sh_n_rgb = ctx->vert_count;
            out_base = out_p;
            /* kept: balance global-alloc priority so out_base beats plane ($13 vs $14) */
            __asm__ ("" : : "r"(out_base), "r"(out_base));
            ctx->list_in = out_p;
            ctx->list_out = in_p;
            in_p[sh_n_rgb] = in_p[0];
            ctx->cross_budget = 2;

            while (sh_n_rgb != 0) {
                unsigned int o0;
                unsigned int o1;
                v0_tail = (FrustumClipVert **)in_p[0];
                o0 = ((FrustumClipVert *)v0_tail)->outcode;
                o0 &= mask;
                v1_head = (FrustumClipVert **)in_p[1];
                o1 = ((FrustumClipVert *)v1_head)->outcode;
                o1 &= mask;

                if (o0 == 0) {
                    *out_p++ = (FrustumClipVert *)v0_tail;
                }
                sh_n_rgb--;
                if (o0 != o1) {
                    FrustumClipVert *new_v;
                    int d0;
                    if (o0 != 0) {
                        new_v = (FrustumClipVert *)v0_tail;
                        v0_tail = v1_head;
                        v1_head = (FrustumClipVert **)new_v;
                    }
                    d0 = ctx->cross_budget;
                    if (--d0 != -1) {
                        int d1;
                        unsigned int w1;
                        ctx->cross_budget = d0;
                        d0 = ((FrustumClipVert *)v0_tail)->dist[plane];
                        d1 = ((FrustumClipVert *)v1_head)->dist[plane];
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
                            w0 = ((FrustumClipVert *)v0_tail)->pos.w[0];
                            w1 = ((FrustumClipVert *)v1_head)->pos.w[0];
                            GTE_RTPS();

                            GTE_CTC2(8, w0);
                            GTE_CTC2(10, w1);
                            w0 &= 0xffff0000;
                            w1 &= 0xffff;
                            w0 |= w1;
                            GTE_CTC2(9, w0);
                            w0 = ((FrustumClipVert *)v0_tail)->pos.w[1];
                            w1 = ((FrustumClipVert *)v1_head)->pos.w[1];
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
                            out_p[-1] = new_v;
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
                            mask = 1;
                            mask <<= plane;
                        }
                    }
                }
                in_p++;
            }

            sh_n_rgb = out_p - out_base;
            ctx->vert_count = sh_n_rgb;
            ret = 0;
            if (sh_n_rgb < 3)
                goto restore;
        }
        plane++;
        mask = 1;
    } while (plane < 5);

    {
        int n;
        FrustumClipVert *va;
        FrustumClipVert *vb;
        void *last_pkt;
        unsigned int p0_sh;
        unsigned char *ot;
        unsigned int ot_next;

        sh_n_rgb = ctx->color.w;
        vp = (FrustumClipVert *)ctx->pkt_start;
        sh_n_rgb |= 0x08000000;
        n = ctx->vert_count * (int)sizeof(*v1_head);
        v1_head = ctx->list_in;
        v0_tail = (FrustumClipVert **)((char *)v1_head + n) - 1;
        /* kept: prevent backward sched2 from hoisting *v1_head load above v0_tail computation */
        __asm__ volatile ("");
        last_pkt = 0;
        va = *v1_head++;
        vb = *v0_tail--;
        if (v1_head < v0_tail) {
            int more;
            do {
                ClipPolyF4 *q = (ClipPolyF4 *)vp;
                ClipPolyF4 *next_pkt = q + 1;
                unsigned int sxy0, sxy1, sxy2, sxy3;
                SWL_OFF((unsigned int)next_pkt << 8, q, 2);
                q->h.hdr.len = 5;
                sxy0 = va->sxy;
                sxy1 = vb->sxy;
                q->sxy0 = sxy0;
                q->sxy2 = sxy1;
                va = *v1_head++;
                vb = *v0_tail--;
                sxy2 = va->sxy;
                sxy3 = vb->sxy;
                /* kept: keep last_pkt = pkt after sxy2/sxy3 loads in backward sched2 */
                __asm__ volatile ("");
                /* kept: volatile stores pin sxy1/rgb ordering around the loop comparison in sched2. */
                *(volatile unsigned int *)&q->sxy1 = sxy2;
                more = (v1_head < v0_tail);
                *(volatile unsigned int *)&q->rgb = sh_n_rgb;
                q->sxy3 = sxy3;
                last_pkt = q;
                vp = (FrustumClipVert *)next_pkt;
            } while (more);
        }
        ctx->pkt_end = (void *)vp;
        if (v1_head == v0_tail) {
            ClipPolyF3 *tri = (ClipPolyF3 *)vp;
            unsigned int sxy0, sxy1;
            sh_n_rgb &= ~0x08000000;
            sxy0 = va->sxy;
            sxy1 = vb->sxy;
            tri->sxy0 = sxy0;
            tri->sxy2 = sxy1;
            va = *v1_head;
            tri->tag = 0x04000000;
            tri->rgb = sh_n_rgb;
            tri->sxy1 = va->sxy;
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
