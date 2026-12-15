#include "vector_math.h"
#include "gtmain_internal.h"

#include "image_entry.h"

enum {
    CAR_TEX_BANK_HIGH = 0,
    CAR_TEX_BANK_BASE = 1,
    CAR_TEX_BANK_MID = 2
};

struct RenderCtx;
struct ShadowMesh;
struct RenderInfo { unsigned char pad_0[24]; int scale; };
struct RenderPlacement {
    Vec3i pos;
    int rest[7];
};
struct RenderAssets {
    char pad_0[0x38];
    struct ShadowMesh *shadow;
    int models[1];
};
struct RenderWheel {
    Vec3i pos;
    short x, y, z;
    unsigned char pad_0[2];
    short scale, angle;
};
struct RenderAngle {
    char pad_1[0x22];
    short angle;
    char pad_2[0x20];
};
struct CarRenderInput {
    char pad_3[0x10];
    short image;
    char pad_4[0x24];
    short steer;
    char pad_5[4];
    short drawImage;
    char pad_6[0x52];
    union {
        struct RenderAngle angles[4];
        struct { char pad_0[0x49]; unsigned char mode; } image;
    } visual;
    char pad_7[0x438];
    short heading[2];
    char pad_8[0x1fc];
    int progress;
    char pad_9[12];
    struct RenderWheel wheels[4];
    char pad_10[0x6c];
    struct RenderPlacement nearPlacement;
    struct RenderPlacement farPlacement;
    char pad_11[0x1c];
    struct RenderAssets *assets;
    unsigned char pad_14[2];
    unsigned short flags;
};
struct CarModelRenderCtx {
    struct RenderInfo *info;
    char pad_12[0x28];
    Vec3i view;
    char pad_13[0x328];
    struct RenderPlacement placement;
    int image;
    char pad_14[0x10];
    short progress;
    char pad_15[10];
    unsigned short location, flags;
    Vec3i wheel;
    char pad_16[8];
    short rotation[10];
};

extern struct ImageEntry g_gtmain_car_image_entries[];
int car_body_render(void *, void *, int);
void wheel_mesh_render(void *, int, int);
struct ShadowRenderCtx;
void car_shadow_render(struct ShadowRenderCtx *, struct ShadowMesh *);

int draw_car_model(struct CarModelRenderCtx *out, struct CarRenderInput *in, int mode)
{
    int lod_dist, location, result, x, y, z, detail, i;
    struct RenderAssets *assets;

    lod_dist = (long long)in->progress * 4096 / 600000;
    if (lod_dist >= 4096)
        lod_dist = 4096;
    out->progress = lod_dist;
    assets = in->assets;
    out->placement = in->nearPlacement;
    location = g_gtmain_car_image_entries[in->image].location;
    switch (in->visual.image.mode) {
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
    if (in->drawImage) {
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
        out->flags = in->flags;
        i = 0;
        do {
            int steering, heading, angle;
            if (!(i & 2)) {
                steering = -in->steer;
                heading = in->heading[0];
            } else {
                steering = 0;
                heading = in->heading[1];
            }
            angle = in->visual.angles[i].angle;
            if (i & 1) {
                steering -= 1024;
                angle = -angle;
            } else {
                steering += 1024;
            }
            rotation_from_yxz(out->rotation, (short)steering, heading, (short)angle);
            wheel_apply_matrix((struct WheelTransformCtx *)out, in->wheels[i].angle);
            wheel_world_pos((struct WheelTransformCtx *)out, in->wheels[i].x, in->wheels[i].y, in->wheels[i].z);
            in->wheels[i].pos = out->wheel;
            wheel_mesh_render((struct RenderCtx *)out, in->wheels[i].scale << 4, detail);
            i++;
        } while (i < 4);
    }
    if ((unsigned int)result < 2) {
        out->placement = in->farPlacement;
        car_shadow_render((struct ShadowRenderCtx *)out, assets->shadow);
    }
    return result;
}
