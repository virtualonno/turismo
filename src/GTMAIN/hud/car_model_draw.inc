#include "../vector_math.h"
#include "../gtmain_internal.h"

#include "graphics/graphics_decls.h"

enum {
    CAR_TEX_BANK_HIGH = 0,
    CAR_TEX_BANK_BASE = 1,
    CAR_TEX_BANK_MID = 2
};

struct RenderCtx;
struct ShadowMesh;
struct RenderInfo { unsigned char pad_0[24]; int scale; };
struct RenderAssets {
    char pad_0[0x38];
    struct ShadowMesh *shadow;
    int models[1];
};
struct CarModelRenderCtx {
    struct RenderInfo *info;
    char pad_12[0x28];
    Vec3i view;
    SVECTOR obj_cam;
    MATRIX cam_mat;
    int mv_mat[5];
    int light_mat[5];
    int color_mat[5];
    ScratchSubdivHead subdiv_hdr;
    ScratchSubdivVert *subdiv_stk[25];
    ScratchSubdivVert subdiv_v[35];
    RenderPose placement;
    int image;
    char pad_14[0x10];
    short progress;
    char pad_15[10];
    unsigned short location, flags;
    Vec3i wheel;
    char pad_16[8];
    short rotation[10];
};

void wheel_mesh_render(WheelMeshRenderCtx *, int, int);
struct ShadowRenderCtx;

int draw_car_model(struct CarModelRenderCtx *out, CarSlot *in, int mode)
{
    int lod_dist, location, result, x, y, z, detail, i;
    struct RenderAssets *assets;

    lod_dist = (long long)(int)in->phys.travel * 4096 / 600000;
    if (lod_dist >= 4096)
        lod_dist = 4096;
    out->progress = lod_dist;
    assets = (struct RenderAssets *)in->data;
    out->placement = in->pose[0];
    location = g_gtmain_car_image_entries[in->entry].location;
    switch (in->phys.w[0].surface_detail) {
    case CAR_TEX_BANK_BASE:
        break;
    case CAR_TEX_BANK_MID:
        location += 256;
        break;
    case CAR_TEX_BANK_HIGH:
        location += 512;
        break;
    }
    out->image = location << 16;
    result = car_body_render(out, assets->models, mode);
    if (result < 0)
        return result;
    if (in->phys.brake_pedal) {
        car_emit_clut_swap((unsigned int *)g_gtmain_ot_cur_prio6_bg, location, 0x1ff0120);
        car_emit_clut_swap((unsigned int *)g_gtmain_ot_cur_prio1_overlay, location, 0x1ff0120);
    }
    {
        int vx = out->view.x, px = out->placement.pos.x;
        int vy = out->view.y, py = out->placement.pos.y;
        int vz = out->view.z, pz = out->placement.pos.z;
        x = px - vx;
        if (x < 0) x = -x;
        y = py - vy;
        if (y < 0) y = -y;
        z = pz - vz;
        if (z < 0) z = -z;
    }
    if (x < y) { lod_dist = x; x = y; y = lod_dist; }
    if (x < z) { lod_dist = x; x = z; z = lod_dist; }
    if (y < z) { lod_dist = y; y = z; z = lod_dist; }
    lod_dist = x + (y >> 1);
    x = lod_dist + (z >> 2);
    x = (long long)(x * 12) / out->info->scale;
    if (x <= 0x3fffff) {
        if (x > 0x200000) detail = 4;
        else if (x > 0x100000) detail = 3;
        else if (x > 0x80000) detail = 2;
        else detail = x > 0x40000;
        out->location = location;
        out->flags = in->tpage;
        i = 0;
        do {
            int steering, heading, angle;
            if (!(i & 2)) {
                steering = -in->phys.steer_angle;
                heading = in->phys.cfg.camber_f;
            } else {
                steering = 0;
                heading = in->phys.cfg.camber_r;
            }
            angle = in->phys.w[i].spin_angle;
            if (i & 1) {
                steering -= 1024;
                angle = -angle;
            } else {
                steering += 1024;
            }
            rotation_from_yxz(out->rotation, (short)steering, heading, (short)angle);
            wheel_apply_matrix((struct WheelTransformCtx *)out, in->wheel_place[i].width_over_radius);
            wheel_world_pos((struct WheelTransformCtx *)out, in->wheel_place[i].offset.vx, in->wheel_place[i].offset.vy, in->wheel_place[i].offset.vz);
            in->wheel_place[i].pos = out->wheel;
            wheel_mesh_render((struct RenderCtx *)out, in->wheel_place[i].radius << 4, detail);
            i++;
        } while (i < 4);
    }
    if ((unsigned int)result < 2) {
        out->placement = in->pose[1];
        car_shadow_render((struct ShadowRenderCtx *)out, assets->shadow);
    }
    return result;
}
