#include <sys/types.h>
#include <libgte.h>
#include "car_model_render.h"
#include "gtos_internal.h"

void wheel_mesh_render(WheelMeshRenderCtx *ctx, int scale, int model_idx);

void car_wheels_render(char *ctx, WheelSpec *spec, int bank_in, int steer, int spin)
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
        rotation_from_yxz(((WheelTransformCtx *)ctx)->wheel.mat, (short)yaw, (short)pitch, (short)bank);
        wheel_apply_matrix((WheelTransformCtx *)ctx, aspect);
        px = wp->vx;
        py = wp->vy;
        pz = wp->vz;
        if (i & 1) {
            px += (-w) >> 1;
        } else {
            px += w >> 1;
        }
        wheel_world_pos((WheelTransformCtx *)ctx, px, py, pz);
        wheel_mesh_render(ctx, r << 4, 0);
    }
}
