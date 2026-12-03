#include <sys/types.h>
#include <libgte.h>
#include "camera_setup.h"
#include "vector_math.h"
#include "car_pose.h"
#include "gtmain_internal.h"
#include "camera_view.h"
#include "gt_render.h"

void set_camera(RenderCtx *ctx, CameraPose *cam);
void set_depth_cue(RenderCtx *ctx, int far_color, int dqa, int dqb);
int car_body_render(void *, void *, int);

typedef struct {
    CameraPose pose;
    int tail_padding;
} MenuModelCameraCfg;

typedef struct {
    int before_ofx_padding[6];
    int ofx, ofy;
    unsigned short h;
    char before_obj_xform_padding[830];
    ObjXform obj_xf;
    unsigned int uv_clut_base;
    short flip_cull, env_shift;
    unsigned int env_mask, env_clut_tp;
    short gte_off_x, gte_off_y, env_fade;
    short pad39e;
    unsigned int *ot;
} ScratchCtx3C6;

void render_menu_model(int ot, int cx, int cy, int cam_yaw, int cam_pitch,
                   int cam_roll, int rx, int ry, int rz, int x, int y, int z,
                   int y_offset, int car, int uv_tpage, unsigned short uv_clut,
                   int env_tpage, unsigned short env_clut, int depth,
                   int gte_x, int gte_y)
{
    MenuModelCameraCfg cfg;
    CameraPose *cfgp = &cfg.pose;
    VECTOR offset;
    ScratchCtx3C6 *sp = (ScratchCtx3C6 *)0x1f800000;
    ObjXform *obj = &sp->obj_xf;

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
    transform_init((RenderPose *)cfg.pose.pos);
    rotation_from_yxz((short *)cfg.pose.rot_mat.word, (short)cam_pitch, (short)cam_yaw, (short)cam_roll);
    cfg.pose.pos[0] = 0;
    cfg.pose.pos[1] = 0xcccc;
    cfg.pose.pos[2] = -0xc0000;
    rotate_vector_long(cfg.pose.pos, (short *)cfg.pose.rot_mat.word, cfg.pose.pos);
    camera_build_view_rotation(cfgp, k_gtmain_view_identity_matrix);
    set_camera((RenderCtx *)sp, cfgp);
    set_depth_cue((RenderCtx *)sp, 0, 256, 0);

    {
        unsigned int h = sp->h;
        int ofx = sp->ofx;
        int ofy;
        __asm__ volatile ("ctc2 %0, $26" : : "r"(h));
        ofy = sp->ofy;
        __asm__ volatile ("ctc2 %0, $24" : : "r"(ofx));
        __asm__ volatile ("ctc2 %0, $25" : : "r"(ofy));
    }

    sp->uv_clut_base = (unsigned int)uv_clut << 16;
    sp->env_mask = 0x10000000;
    sp->env_shift = 6;
    sp->env_clut_tp = ((unsigned int)(env_tpage | 0x20) << 16) | env_clut;
    sp->env_fade = 0;
    sp->gte_off_x = gte_x;
    sp->gte_off_y = gte_y;
    transform_init((RenderPose *)&sp->obj_xf);
    rotation_from_yxz(sp->obj_xf.mat, (short)ry, (short)rx, (short)rz);
    obj->pos[0] = x;
    sp->obj_xf.pos[1] = y;
    sp->obj_xf.pos[2] = z;
    offset.vx = 0;
    offset.vy = y_offset;
    offset.vz = 0;
    rotate_vector_long((int *)&offset, sp->obj_xf.mat, (int *)&offset);
    vector_subtract(sp->obj_xf.pos, sp->obj_xf.pos, (int *)&offset);
    sp->flip_cull = 0;
    sp->ot = (unsigned int *)ot;
    car_body_render(sp, (char *)car + 60, 1);
}
