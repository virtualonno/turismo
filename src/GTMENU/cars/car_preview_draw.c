#include <sys/types.h>
#include <libgte.h>
#include "graphics/gt_render.h"
#include "hw/psx_hw.h"
#include "camera/camera_view.h"
#include "car/car_model_render.h"
#include "car/car_model_load.h"
#include "../rotary_car.h"
#include "render/shadow_render_ctx.h"
#include "../car_db.h"
#include "shop/garage_car.h"
#include "../gtmenu_internal.h"
#include "car/car_decls.h"
#include "../gtmenu_domain_decls.h"
#include "math/math_decls.h"
#include "../item_list.h"
#include "hw/gte_inline.h"
#include "hw/psx_intrinsics.h"
#include "render/shadow.h"
#include "../gtmenu_data_externs.h"

typedef struct CarPreviewModel {
    char pad_0[18];
    short y_lo;
    char pad_1[30];
    short y_hi;
    char pad_2[4];
    void *shadow;
    int body;
} CarPreviewModel;


void transform_init(PlacementTransform *xf);
struct ShadowMesh;

/* Sets up the showroom GTE viewport and camera frustum, draws the car body, wheels, and ground shadow, and projects the 64-segment turntable disc. */
void menu_car_preview_draw(int preview_slot)
{
    CamCfg cfg;
    CamCfg *cfgp = &cfg;
    int *pos = cfg.pos;
    ScratchCtx *sp = (ScratchCtx *)PSX_SCRATCHPAD_ADDR;
    CarPreviewModel *car;
    int ot_base = get_car_preview_ot_us();

    if (g_gtmenu_showroom_render_active != 0) {
        int nx, ny, nz;
        int ax, ay;
        int lzc, bits, shift;
        unsigned int c_sxy, prev_sxy;
        unsigned int *pkt;
        unsigned int *ot_disc;
        unsigned int *mat_p;
        int i;
        unsigned short clut;
        int car_y;
        const short *rotation;

        {
            const struct CarPreviewViewportRect *view = &g_gtmenu_car_preview_viewport;
            int y = (short)view->y;
            unsigned short x = view->x;
            short w = (short)view->w;
            int h = view->h;
            cfg.margin_x = 16;
            cfg.margin_y = 16;
            cfg.x1 = x + w;
            cfg.y1 = y + h;
            cfg.x0 = x;
            cfg.y0 = y;
            cfg.cx = x + w / 2;
            cfg.cy = y + (short)h / 2;
        }
        cfg.dist = g_gtmenu_showroom_cam_zoom;

        camera_build_frustum((CameraView *)cfgp);
        camera_build_frustum((CameraView *)cfgp);
        transform_init((PlacementTransform *)pos);
        rotation_from_yxz(cfg.rot, (short)(g_gtmenu_showroom_car_yaw + 2048), g_gtmenu_showroom_cam_pitch, 0);
        pos[0] = 0;
        pos[1] = 0xcccc;
        pos[2] = -0xc0000;
        rotate_vector_long(pos, (int *)cfg.rot, pos);
        camera_build_view_rotation((char *)cfgp, k_gtmenu_identity_rot_mat);
        set_camera((RenderCtx *)PSX_SCRATCHPAD_ADDR, (CameraPose *)cfgp);
        set_depth_cue((RenderCtx *)PSX_SCRATCHPAD_ADDR, 0, 256, 0);

        {
            unsigned int h = sp->dist;
            int ofx = sp->ofx;
            int ofy;
            GTE_CTC2(26, h);
            ofy = sp->ofy;
            GTE_CTC2(24, ofx);
            GTE_CTC2(25, ofy);
        }

        clut = g_gtmenu_car_preview_slots[g_gtmenu_showroom_color_idx].pal_idx;
        sp->env_clut_tp = 0x003f7968;
        sp->env_mask = g_gtmenu_car_preview_flags;
        sp->env_shift = 6;
        sp->gte_off_x = 64;
        sp->gte_off_y = 64;
        sp->env_fade = g_gtmenu_showroom_car_shine;
        sp->uv_clut_base = clut << 16;
        transform_init((PlacementTransform *)&sp->obj_x);

        car = (CarPreviewModel *)g_gtmenu_car_preview_slots[0].model_ptr;
        car_y = (car->y_hi - car->y_lo) << 4;
        sp->flip_cull = 0;
        sp->ot = (void *)ot_base;
        sp->obj_y = car_y;
        draw_car_body_3d((CarBodyRenderCtx *)PSX_SCRATCHPAD_ADDR, (CarLodTable *)&car->body, 1);

        sp->clut = g_gtmenu_car_preview_slots[g_gtmenu_showroom_color_idx].pal_idx;
        sp->tpage = g_gtmenu_car_preview_slots[g_gtmenu_showroom_color_idx].tex_idx;
        draw_car_wheels_3d((CarBodyRenderCtx *)PSX_SCRATCHPAD_ADDR, (WheelSpec *)car, 0, 0, 0);

        sp->obj_y = 0;
        car_shadow_render((ShadowRenderCtx *)PSX_SCRATCHPAD_ADDR, (struct ShadowMesh *)car->shadow);

        rotation_from_yxz(cfg.rot, 0, g_gtmenu_showroom_cam_pitch, 0);
        pos[0] = 0;
        pos[1] = 0xcccc;
        pos[2] = -0xc0000;
        rotate_vector_long(pos, (int *)cfg.rot, pos);
        camera_build_view_rotation((char *)cfgp, k_gtmenu_identity_rot_mat);

        mat_p = cfg.cam_mat;
        ot_disc = &((unsigned int *)ot_base)[128];
        nx = pos[0];
        ny = pos[1];
        nz = pos[2];
        nx = -nx;
        ny = -ny;
        nz = -nz;
        ax = nx < 0 ? -nx : nx;
        ay = ny < 0 ? -ny : ny;
        ax |= ay;
        ay = nz < 0 ? -nz : nz;
        ax |= ay;

        GTE_LZC(ax, lzc);
        {
            int t = 18;
            bits = 31 - lzc;
            if (bits < t) {
                bits = t;
            }
            t = bits - t;
            bits -= 12;
            if (bits < 0) {
                bits = 0;
            }
            nx >>= bits;
            ny >>= bits;
            nz >>= bits;
            shift = t;
        }

        GTE_MTC2_2(0, (nx & 0xffff) | (ny << 16), 1, nz);
        set_rot_matrix_neg_y(mat_p);
        GTE_MVMVA(0x486012);
        GTE_MFC2_3_PLAIN(25, nx, 26, ny, 27, nz);
        GTE_CTC2_3_PLAIN(5, nx, 6, ny, 7, nz);

        GTE_MTC2_SAME2_CMD(0, 1, 0, GTE_OP_RTPS);
        rotation = k_gtmenu_identity_rot_mat;
        nx = rotation[10] >> shift;
        nz = rotation[1034] >> shift;
        nx &= 0xffff;
        GTE_MFC2(14, c_sxy);
        GTE_MTC2_2_CMD(0, nx, 1, nz, GTE_OP_RTPS);
        nx = rotation[74] >> shift;
        nz = rotation[1098] >> shift;
        pkt = g_gpu_pkt_ptr;
        nx &= 0xffff;
        GTE_MFC2(14, prev_sxy);

        i = 64;
        {
            short *sinp = gt_sin_tbl;
            short *cosp = k_gtmenu_rcos_table;
            unsigned int tag = 0x06000000;
            unsigned int col = 0x32404040;
            do {
            unsigned int cur_sxy;
            int idx;
            unsigned int ot_next;
            unsigned int sh;
            GTE_MTC2_2_CMD(0, nx, 1, nz, GTE_OP_RTPS);
            i += 64;
            idx = i & 0xfff;
            nx = sinp[idx] >> shift;
            nz = cosp[idx] >> shift;
            nx = (nx * 2867) >> 12;
            nz = (nz * 2867) >> 12;
            nx &= 0xffff;
            cur_sxy = prev_sxy;
            GTE_MFC2(14, prev_sxy);
            pkt[4] = cur_sxy;
            pkt[0] = tag;
            pkt[1] = col;
            pkt[2] = c_sxy;
            pkt[3] = 0;
            pkt[5] = 0;
            pkt[6] = prev_sxy;
            sh = (unsigned int)pkt << 8;
            PSX_OT_LOAD_MEM_RAW(ot_next, ((char *)ot_disc)[2]);
            SWL_OFF(sh, ot_disc, 2);
            PSX_WRITE_U32_UNALIGNED_MEM(ot_next, ((char *)pkt)[2]);
            pkt += 7;
        } while (i <= 4096);
        }
        g_gpu_pkt_ptr = pkt;
        emit_tpage_prim(ot_disc, 544);
    }
}

char g_gtmenu_showroom_render_active = 0;
int g_gtmenu_showroom_car_shine = 0;

static void car_preview_set_visible(int visible)
{
    g_gtmenu_showroom_render_active = visible;
}

struct MenuCarRequest;

void car_preview_load_current_car(struct CarPreviewViewportRect *rect)
{
    CarDbEntry *entry;
    char *mode;
    GarageCar *car;
    struct MenuCarRequest *request;

    entry = car_db_get_table(13)->entries;
    mode = &g_gtmenu_showroom_car_req.mode;
    *mode = 2;
    if (garage_get_current_car() >= 0) {
        car = garage_get_car(garage_get_current_car());
        entry += car->code & 0xfff;
        request = (struct MenuCarRequest *)(mode - sizeof(request->prefix));
        request->entry = entry->spec.code;
        request->index = car->code & 0xfff;
        car_preview_open_gtmenu((struct MenuCarRequest *)request, *rect, car->racing_modification != 0, 0);
        car_preview_set_color_gtmenu(0, car->code >> 12);
        g_gtmenu_showroom_car_shine = car->dirt;
        car_logo_load(entry->spec.code);
    }
}

void car_preview_set_dirt(int dirt_level)
{
    g_gtmenu_showroom_car_shine = dirt_level;
}
