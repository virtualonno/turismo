#include <sys/types.h>
#include <libgte.h>
#include "../camera_setup.h"
#include "../vector_math.h"
#include "../car_pose.h"
#include "car/car_decls.h"
#include "../gtmain_internal.h"
#include "camera/camera_view.h"
#include "graphics/gt_render.h"
#include "hw/psx_hw.h"
#include "hw/gte_inline.h"
#include "render/render_decls.h"
#include "../gtmain_domain_decls.h"


typedef struct MenuModelCameraCfg {
    CameraPose pose;
    unsigned char pad_1[4];
} MenuModelCameraCfg;

void render_menu_model(int ot, int cx, int cy, int cam_yaw, int cam_pitch,
                   int cam_roll, int rx, int ry, int rz, int x, int y, int z,
                   int y_offset, int car, int uv_tpage, unsigned short uv_clut,
                   int env_tpage, unsigned short env_clut, int depth,
                   int gte_x, int gte_y)
{
    MenuModelCameraCfg cfg;
    CameraPose *cfgp = &cfg.pose;
    VECTOR offset;
    ScratchCtx *sp = (ScratchCtx *)PSX_SCRATCHPAD_ADDR;
    ObjXform *obj = (ObjXform *)&sp->obj_x;

    cfg.pose.view.x0 = 0;
    cfg.pose.view.y0 = 0;
    cfg.pose.view.x1 = 320;
    cfg.pose.view.y1 = 240;
    cfg.pose.view.cx = cx;
    cfg.pose.view.cy = cy;
    cfg.pose.view.dist = depth;
    cfg.pose.view.margin_x = 64;
    cfg.pose.view.margin_y = 64;
    camera_build_frustum(cfgp);
    camera_build_frustum(cfgp);
    transform_init((PlacementTransform *)cfg.pose.pos);
    rotation_from_yxz((short *)cfg.pose.rot_mat.word, (short)cam_pitch, (short)cam_yaw, (short)cam_roll);
    cfg.pose.pos[0] = 0;
    cfg.pose.pos[1] = 0xcccc;
    cfg.pose.pos[2] = -0xc0000;
    rotate_vector_long(cfg.pose.pos, (short *)cfg.pose.rot_mat.word, cfg.pose.pos);
    camera_build_view_rotation(cfgp, identity_matrix);
    set_camera((RenderCtx *)sp, cfgp);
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
    transform_init((PlacementTransform *)obj);
    rotation_from_yxz(obj->mat, (short)ry, (short)rx, (short)rz);
    obj->pos[0] = x;
    obj->pos[1] = y;
    obj->pos[2] = z;
    offset.vx = 0;
    offset.vy = y_offset;
    offset.vz = 0;
    rotate_vector_long((int *)&offset, obj->mat, (int *)&offset);
    vector_subtract(obj->pos, obj->pos, (int *)&offset);
    sp->flip_cull = 0;
    sp->ot = (unsigned int *)ot;
    car_body_render(sp, (char *)car + 60, 1);
}

void pad_info_act_gtos_alias(struct CarPreviewPose *obj)
{
#include "car/car_preview_pose_init.inc"
}

#define CAR_PREVIEW_POSE_STEP_FN spin_object_update
#include "car/car_preview_pose_step.inc"
#undef CAR_PREVIEW_POSE_STEP_FN

void spin_object_draw(struct CarPreviewPose *obj, int ot, int x, int y, int a4, int a5, int a6, unsigned short a7, int a8, unsigned short a9, int a10, int a11, int a12)
{
    render_menu_model(ot, x, y, 0, 0, 0, obj->rx, obj->ry, obj->rz, obj->x, obj->y, obj->z, a4, a5, a6, a7, a8, a9, a10, a11, a12);
}
