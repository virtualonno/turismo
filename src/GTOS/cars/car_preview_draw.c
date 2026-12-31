#include <sys/types.h>
#include <libgte.h>
#include "camera/camera_view.h"
#include "car/car_model_render.h"
#include "car/car_decls.h"
#include "graphics/gt_render.h"
#include "hw/psx_hw.h"
#include "../gtos_internal.h"
#include "hw/gte_inline.h"
#include "math/vec.h"


void car_preview_draw(int ot, int cx, int cy, int cam_yaw, int cam_pitch,
                   int cam_roll, int rx, int ry, int rz, int x, int y, int z,
                   int y_offset, int car, int uv_tpage, unsigned short uv_clut,
                   int env_tpage, unsigned short env_clut, int depth,
                   int gte_x, int gte_y)
{
    CamCfg cfg;
    CamCfg *cfgp = &cfg;
    VECTOR offset;
    ScratchCtx *sp = (ScratchCtx *)PSX_SCRATCHPAD_ADDR;
    ObjXform *obj = (ObjXform *)&sp->obj_x;

    cfg.x0 = 0;
    cfg.y0 = 0;
    cfg.x1 = 320;
    cfg.y1 = 240;
    cfg.cx = cx;
    cfg.cy = cy;
    cfg.dist = depth;
    cfg.margin_x = 64;
    cfg.margin_y = 64;
    camera_build_frustum((CameraView *)cfgp);
    camera_build_frustum((CameraView *)cfgp);
    transform_init((struct PlacementTransform *)cfg.pos);
    rotation_from_yxz(cfg.rot, (short)cam_pitch, (short)cam_yaw, (short)cam_roll);
    cfg.pos[0] = 0;
    cfg.pos[1] = 0xcccc;
    cfg.pos[2] = -0xc0000;
    rotate_vector_long(cfg.pos, (int *)cfg.rot, cfg.pos);
    camera_build_view_rotation((CameraPose *)cfgp, identity_matrix);
    set_camera((RenderCtx *)sp, (CameraPose *)cfgp);
    set_depth_cue((RenderCtx *)sp, 0, 256, 0);

    {
        unsigned int h = sp->dist;
        int ofx = sp->ofx;
        int ofy;
        GTE_CTC2(26, h);
        ofy = sp->ofy;
        GTE_CTC2(24, ofx);
        GTE_CTC2(25, ofy);
    }

    sp->uv_clut_base = (unsigned int)uv_clut << 16;
    sp->env_mask = 0x10000000;
    sp->env_shift = 6;
    sp->env_clut_tp = ((unsigned int)(env_tpage | 0x20) << 16) | env_clut;
    sp->env_fade = 0;
    sp->gte_off_x = gte_x;
    sp->gte_off_y = gte_y;
    transform_init((struct PlacementTransform *)obj);
    rotation_from_yxz(obj->mat, (short)ry, (short)rx, (short)rz);
    obj->pos[0] = x;
    obj->pos[1] = y;
    obj->pos[2] = z;
    offset.vx = 0;
    offset.vy = y_offset;
    offset.vz = 0;
    rotate_vector_long((int *)&offset, (int *)obj->mat, (int *)&offset);
    vec_sub((VECTOR *)obj->pos, (VECTOR *)obj->pos, &offset);
    sp->flip_cull = 0;
    sp->ot = (unsigned int *)ot;
    car_body_render((CarBodyRenderCtx *)sp, (CarLodTable *)&((struct ModelSet *)car)->count, 1);
}

static void car_preview_pose_init(struct CarPreviewPose *obj)
{
#include "car/car_preview_pose_init.inc"
}

#define CAR_PREVIEW_POSE_STEP_STATIC
#define CAR_PREVIEW_POSE_STEP_FN car_preview_pose_step
#include "car/car_preview_pose_step.inc"
#undef CAR_PREVIEW_POSE_STEP_FN
#undef CAR_PREVIEW_POSE_STEP_STATIC

static void car_preview_draw_pose(struct Obj *obj, int ot, int cx, int cy, int y_offset, int car, int uv_tpage, unsigned short uv_clut, int env_tpage, unsigned short env_clut, int depth, int gte_x, int gte_y)
{
    car_preview_draw(ot, cx, cy, 0, 0, 0, obj->rx, obj->ry, obj->rz, obj->x, obj->y, obj->z, y_offset, car, uv_tpage, uv_clut, env_tpage, env_clut, depth, gte_x, gte_y);
}
