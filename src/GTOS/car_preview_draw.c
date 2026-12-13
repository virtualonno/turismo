#include <sys/types.h>
#include <libgte.h>
#include "camera_view.h"
#include "car_model_render.h"
#include "gt_render.h"
#include "psx_hw.h"
#include "gtos_internal.h"

void camera_build_frustum(void *);
void camera_build_view_rotation(CameraPose *cam, char *basis);
void set_camera(RenderCtx *ctx, CameraPose *cam);
void set_depth_cue(RenderCtx *ctx, int far_color, int dqa, int dqb);
VECTOR *vec_sub(VECTOR *dst, VECTOR *a, VECTOR *b);
int car_body_render(CarBodyRenderCtx *ctx, CarLodTable *lod_tbl, int force_lod);

typedef struct {
    int lead_padding[6];
    int ofx, ofy;
    unsigned short h;
    char after_proj_padding[830];
    ObjXform obj_xf;
    unsigned int uv_clut_base;
    short flip_cull, env_shift;
    unsigned int env_mask, env_clut_tp;
    short gte_off_x, gte_off_y, env_fade;
    short pad39e;
    unsigned int *ot;
} CarPreviewScratch;

void car_preview_draw(int ot, int cx, int cy, int cam_yaw, int cam_pitch,
                   int cam_roll, int rx, int ry, int rz, int x, int y, int z,
                   int y_offset, int car, int uv_tpage, unsigned short uv_clut,
                   int env_tpage, unsigned short env_clut, int depth,
                   int gte_x, int gte_y)
{
    CamCfg cfg;
    CamCfg *cfgp = &cfg;
    VECTOR offset;
    CarPreviewScratch *sp = (CarPreviewScratch *)PSX_SCRATCHPAD_ADDR;
    ObjXform *obj = &sp->obj_xf;

    cfg.x0 = 0;
    cfg.y0 = 0;
    cfg.x1 = 320;
    cfg.y1 = 240;
    cfg.cx = cx;
    cfg.cy = cy;
    cfg.dist = depth;
    cfg.margin_x = 64;
    cfg.margin_y = 64;
    camera_build_frustum(cfgp);
    camera_build_frustum(cfgp);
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
    transform_init((struct PlacementTransform *)&sp->obj_xf);
    rotation_from_yxz(sp->obj_xf.mat, (short)ry, (short)rx, (short)rz);
    obj->pos[0] = x;
    sp->obj_xf.pos[1] = y;
    sp->obj_xf.pos[2] = z;
    offset.vx = 0;
    offset.vy = y_offset;
    offset.vz = 0;
    rotate_vector_long((int *)&offset, (int *)sp->obj_xf.mat, (int *)&offset);
    vec_sub((VECTOR *)sp->obj_xf.pos, (VECTOR *)sp->obj_xf.pos, &offset);
    sp->flip_cull = 0;
    sp->ot = (unsigned int *)ot;
    car_body_render((CarBodyRenderCtx *)sp, (CarLodTable *)&((struct ModelSet *)car)->count, 1);
}

struct CarPreviewPose {
    short rx, ry, rz, pad;
    int x, y, z;
    short cnt;
};

static void car_preview_pose_init(struct CarPreviewPose *obj)
{
    obj->rx = 0x4c0;
    obj->ry = 0x6a0;
    obj->y = 0x2ee0;
    obj->rz = 0;
    obj->x = 0;
    obj->z = 0xfff2d100;
    obj->cnt = 0x78;
}

static void car_preview_pose_step(struct CarPreviewPose *obj, int spin)
{
    if (obj->cnt > 0) {
        obj->rx = (obj->rx + 24) & 0xfff;
        obj->ry = (obj->ry + 20) & 0xfff;
        obj->rz = obj->rz & 0xfff;
        obj->cnt--;
        obj->x = obj->x;
        obj->y -= 100;
        obj->z += 7200;
    } else if (spin != 0) {
        obj->ry = (obj->ry + 12) & 0xfff;
    }
}

static void car_preview_draw_pose(struct Obj *obj, int ot, int cx, int cy, int y_offset, int car, int uv_tpage, unsigned short uv_clut, int env_tpage, unsigned short env_clut, int depth, int gte_x, int gte_y)
{
    car_preview_draw(ot, cx, cy, 0, 0, 0, obj->rx, obj->ry, obj->rz, obj->x, obj->y, obj->z, y_offset, car, uv_tpage, uv_clut, env_tpage, env_clut, depth, gte_x, gte_y);
}
