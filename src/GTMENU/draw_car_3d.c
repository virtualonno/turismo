#include <sys/types.h>
#include <libgte.h>
#include <inline_c.h>
#include "gte_inline.h"
#include "camera_view.h"
#include "model_lod.h"
#include "car_model_render.h"
#include "gtmenu_internal.h"

int select_model_lod(ModelLodTable *tbl, int *pos, int fov_scale);
void gte_load_clip_planes(RenderCtx *ctx);
unsigned int frustum_cull_points(FrustumView *view, FrustumPoint *pts, int count);
void matrix_mul_svec(SVECTOR *out, const MATRIX *matrix, const SVECTOR *in);
struct Model;
struct ModelClippedRenderCtx;
void model_draw_unclipped(struct Model *model, void *ctx_arg);
void model_draw_clipped(struct Model *model, struct ModelClippedRenderCtx *ctx);

void set_mv_matrix_neg_y(RenderCtx *ctx, short *m);

int draw_car_body_3d(CarBodyRenderCtx *ctx, CarLodTable *lod_tbl, int force_lod)
{
    CarBodyRenderCtx *p1 = ctx;
    CarBodyRenderCtx *p2 = ctx;
    ObjXform *xf = &ctx->obj_xf;
    CarModelDrawState *ms = &ctx->u936.ms;
    int scale;
    int fov_scale;
    int lod;
    int approx_dist;
    int dx, dy, dz;
    int ax, ay, az, axis_dist;
    int exp;
    CarMeshModel *model;
    int lzc, bits, s;
    short *cam_mat;
    short *mv_mat;
    short *env_mat;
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

    ax = dx;
    if (dx < 0) ax = -dx;
    ay = dy;
    if (dy < 0) ay = -dy;
    az = dz;
    if (dz < 0) az = -dz;
    if (ax < ay) { axis_dist = ax; ax = ay; ay = axis_dist; }
    if (ax < az) { axis_dist = ax; ax = az; az = axis_dist; }
    if (ay < az) { axis_dist = ay; ay = az; az = axis_dist; }
    axis_dist = ax + (ay >> 1);
    axis_dist += az >> 2;
    approx_dist = axis_dist;

    fov_scale = p1->cam_cfg[7] << 4;
    lod = select_model_lod((ModelLodTable *)lod_tbl, p2->rel_pos, fov_scale);
    if (lod == -1) {
        return -1;
    }
    if (force_lod != 0) {
        lod = (force_lod != 1) << 1;
    }

    scale = 0x10000;
    exp = 16;
    model = lod_tbl->entries[lod].model;

    {
        int m, t;
        m = dx;
        if (dx < 0) m = -dx;
        t = dy;
        if (dy < 0) t = -dy;
        m |= t;
        t = dz;
        if (dz < 0) t = -dz;
        m |= t;
        gte_ldlzc(m);
        gte_nop();
        gte_nop();
        __asm__ volatile ("mfc2 %0, $31" : "=r"(lzc));
    }

    s = model->shift + 1;
    bits = 31 - lzc;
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
        scale = 0x10000 >> exp;
    } else if (exp < 0) {
        scale = 0x10000 << -exp;
    }

    cam_mat = p1->cam_mat;
    gte_set_rot_neg_y(cam_mat);
    __asm__ volatile ("lwc2 $0, 280(%0)" : : "r"(p2));
    __asm__ volatile ("lwc2 $1, 284(%0)" : : "r"(p2));
    GTE_RTV0();
    __asm__ volatile (
        "swc2 $9, 84(%0)\n\t"
        "swc2 $10, 88(%0)\n\t"
        "swc2 $11, 92(%0)"
        : : "r"(p1) : "memory");
    {
        int tx, ty;
        tx = *(volatile int *)&p1->cam_trans[0];
        ty = p1->cam_trans[1];
        __asm__ volatile ("ctc2 %0, $5" : : "r"(tx));
        tx = p1->cam_trans[2];
        __asm__ volatile ("ctc2 %0, $6" : : "r"(ty));
        __asm__ volatile ("ctc2 %0, $7" : : "r"(tx));
    }

    env_mat = ms->env_mat;
    matrix_mul(env_mat, cam_mat, xf->mat);
    mv_mat = p1->mv_mat;
    matrix_scale(mv_mat, env_mat, (short)scale);
    matrix_shift_right(mv_mat, mv_mat, s);
    set_mv_matrix_neg_y((RenderCtx *)p1, mv_mat);
    gte_load_clip_planes((RenderCtx *)p1);

    {
        SVECTOR *b = p2->bbox;
        int xy0 = *(volatile int *)&model->bbox_min;
        int xy1 = *(volatile int *)&model->bbox_max;
        int z0 = model->bbox_min.vz;
        int z1 = model->bbox_max.vz;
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
        clip = frustum_cull_points((FrustumView *)p1, (FrustumPoint *)b, 8);
    }

    if ((clip & 0x1f) != 0) {
        return -1;
    }

    {
        short *inv = p2->inv_mat;
        matrix_transpose(inv, xf->mat);
        matrix_scale(inv, inv, (short)-scale);
        matrix_mul_svec(&p1->obj_cam, (const MATRIX *)inv, &p2->rel_svec);
    }

    if (ctx->env_mask != 0) {
        int denom;
        int q, fade, level;
        denom = fov_scale >> 8;
        denom = (int)(((long long)denom * 2560) >> 8);
        approx_dist >>= 8;
        q = (approx_dist << 12) / denom;
        fade = 4096 - ctx->env_fade;
        level = 80 - ((q * 80) >> 12);
        if (fade < 0) fade = 0;
        level = (level * fade) >> 12;
        if (level < 0) {
            level = 0;
        } else if (level >= 64) {
            level = 64;
        }
        level |= (level << 16) | (level << 8);
        ms->env_rgb3 = level | 0x26000000;
        ms->env_rgb4 = level | 0x2e000000;
        matrix_shift_right(ms->env_mat, ms->env_mat, ctx->env_shift);
        if (ctx->flip_cull == 0) {
            matrix_negate_y_row(ms->env_mat, ms->env_mat);
        }
        {
            int ox = ctx->gte_off_x;
            int oy = ctx->gte_off_y;
            __asm__ volatile ("ctc2 %0, $13" : : "r"(ox));
            __asm__ volatile ("ctc2 %0, $14" : : "r"(oy));
        }
        {
            unsigned int mat_pair_a, mat_pair_b;
            mat_pair_b = *(volatile unsigned int *)&ctx->u936.ms.env_mat[0];
            mat_pair_a = *(volatile unsigned int *)&ctx->u936.ms.env_mat[2];
            __asm__ volatile ("ctc2 %0, $8" : : "r"(mat_pair_b));
            mat_pair_b = *(volatile unsigned int *)&ctx->u936.ms.env_mat[4];
            __asm__ volatile ("ctc2 %0, $9" : : "r"(mat_pair_a));
            mat_pair_a = *(volatile unsigned int *)&ctx->u936.ms.env_mat[6];
            __asm__ volatile ("ctc2 %0, $10" : : "r"(mat_pair_b));
            mat_pair_b = *(volatile unsigned int *)&ctx->u936.ms.env_mat[8];
            __asm__ volatile ("ctc2 %0, $11" : : "r"(mat_pair_a));
            __asm__ volatile ("ctc2 %0, $12" : : "r"(mat_pair_b));
        }
    }

    {
        unsigned int mat_pair_a, mat_pair_b;
        mat_pair_b = *(volatile unsigned int *)&p1->mv_mat[0];
        mat_pair_a = *(volatile unsigned int *)&p1->mv_mat[2];
        __asm__ volatile ("ctc2 %0, $0" : : "r"(mat_pair_b));
        mat_pair_b = *(volatile unsigned int *)&p1->mv_mat[4];
        __asm__ volatile ("ctc2 %0, $1" : : "r"(mat_pair_a));
        mat_pair_a = *(volatile unsigned int *)&p1->mv_mat[6];
        __asm__ volatile ("ctc2 %0, $2" : : "r"(mat_pair_b));
        mat_pair_b = *(volatile unsigned int *)&p1->mv_mat[8];
        __asm__ volatile ("ctc2 %0, $3" : : "r"(mat_pair_a));
        __asm__ volatile ("ctc2 %0, $4" : : "r"(mat_pair_b));
    }

    ms->model = model;
    ms->verts = model->verts;
    ms->normals = model->normals;
    ctx->pkt = g_gpu_pkt_ptr;
    if (((clip >> 16) & 0x3f) == 0) {
        model_draw_unclipped((struct Model *)model, ctx);
    } else {
        model_draw_clipped((struct Model *)model, (struct ModelClippedRenderCtx *)ctx);
    }
    g_gpu_pkt_ptr = ctx->pkt;
    return lod;
}

void draw_car_wheel(WheelMeshRenderCtx *ctx, int scale, int model_idx);

void draw_car_wheels_3d(CarBodyRenderCtx *ctx, WheelSpec *spec, int bank_in, int steer, int spin)
{
    SVECTOR *wp = spec->pos;
    int i;

    for (i = 0; i < 4; i++, wp++) {
        int w, r, aspect;
        int yaw, pitch, bank;
        int px, py, pz;

        if ((i & 2) == 0) {
            w = spec->front_w;
        } else {
            w = spec->rear_w;
        }
        if ((i & 2) == 0) {
            r = spec->front_r;
        } else {
            r = spec->rear_r;
        }
        aspect = (w << 12) / r;

        if ((i & 2) == 0) {
            yaw = steer;
            pitch = spin;
        } else {
            yaw = 0;
            pitch = spin;
        }
        bank = bank_in;
        if (i & 1) {
            yaw -= 1024;
            bank = -bank;
        } else {
            yaw += 1024;
        }
        rotation_from_yxz(ctx->u936.wheel.obj_xf.mat, (short)yaw, (short)pitch, (short)bank);
        wheel_build_matrix((WheelTransformCtx *)ctx, aspect);
        px = wp->vx;
        py = wp->vy;
        pz = wp->vz;
        if (i & 1) {
            px += (-w) >> 1;
        } else {
            px += w >> 1;
        }
        wheel_transform_pos((WheelTransformCtx *)ctx, px, py, pz);
        draw_car_wheel((WheelMeshRenderCtx *)ctx, r << 4, 0);
    }
}
