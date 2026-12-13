#include <sys/types.h>
#include <libgte.h>
#include "gt_render.h"
#include "psx_hw.h"
#include "camera_view.h"
#include "car_model_render.h"
#include "car_model_load.h"
#include "rotary_car.h"
#include "shadow_render_ctx.h"
#include "car_db.h"
#include "garage_car.h"
#include "gtmenu_internal.h"

typedef struct {
    char lead_padding[18];
    short y_lo;
    char between_bounds_padding[30];
    short y_hi;
    char before_shadow_padding[4];
    void *shadow;
    int body;
} CarPreviewModel;

extern short g_gtmenu_showroom_color_idx;
extern short g_gtmenu_showroom_cam_pitch;
extern int g_gtmenu_showroom_car_shine;
extern short k_gtmenu_identity_rot_mat[];
extern short k_gtmenu_rcos_table[];
extern CarModelLoadEntry g_gtmenu_car_preview_slots[16];

int get_car_preview_ot_us(void);
void *emit_tpage_prim(unsigned int *ot, unsigned short tpage);
void camera_build_frustum(void *cam);
void transform_init(PlacementTransform *xf);
void rotation_from_yxz(short *out, int yaw, int pitch, int roll);
void rotate_vector_long(int *out, int *rotation, int *in);
void camera_build_view_rotation(char *, char *);
void set_camera(RenderCtx *ctx, CameraPose *cam);
struct DepthCueContext;
void set_depth_cue(struct DepthCueContext *ctx, int far_color, int dqa, int dqb);
int draw_car_body_3d(CarBodyRenderCtx *ctx, CarLodTable *lod_tbl, int force_lod);
void draw_car_wheels_3d(CarBodyRenderCtx *ctx, WheelSpec *spec, int bank_in, int steer, int spin);
struct ShadowMesh;
void car_shadow_render(ShadowRenderCtx *ctx, struct ShadowMesh *mesh_arg);
void set_rot_matrix_neg_y(unsigned int *m);

int car_preview_draw(int preview_slot)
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

        camera_build_frustum((void *)cfgp);
        camera_build_frustum((void *)cfgp);
        transform_init((PlacementTransform *)pos);
        rotation_from_yxz(cfg.rot, (short)(g_gtmenu_showroom_car_yaw + 2048), g_gtmenu_showroom_cam_pitch, 0);
        pos[0] = 0;
        pos[1] = 0xcccc;
        pos[2] = -0xc0000;
        rotate_vector_long(pos, (int *)cfg.rot, pos);
        camera_build_view_rotation((char *)cfgp, k_gtmenu_identity_rot_mat);
        set_camera((RenderCtx *)PSX_SCRATCHPAD_ADDR, (CameraPose *)cfgp);
        set_depth_cue((struct DepthCueContext *)PSX_SCRATCHPAD_ADDR, 0, 256, 0);

        {
            unsigned int h = sp->dist;
            int ofx = sp->ofx;
            int ofy;
            __asm__ volatile ("ctc2 %0, $26" : : "r"(h));
            ofy = sp->ofy;
            __asm__ volatile ("ctc2 %0, $24" : : "r"(ofx));
            __asm__ volatile ("ctc2 %0, $25" : : "r"(ofy));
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

        __asm__ volatile (
            "mtc2 %1, $30\n\t"
            "nop\n\t"
            "nop\n\t"
            "mfc2 %0, $31"
            : "=r"(lzc) : "r"(ax));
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

        __asm__ volatile (
            ".set noreorder\n\t"
            "mtc2 %0, $0\n\t"
            "mtc2 %1, $1\n\t"
            ".set reorder"
            : : "r"((nx & 0xffff) | (ny << 16)), "r"(nz));
        set_rot_matrix_neg_y(mat_p);
        __asm__ volatile ("nop; nop; c2 0x486012");
        __asm__ volatile (
            "mfc2 %0, $25\n\t"
            "mfc2 %1, $26\n\t"
            "mfc2 %2, $27"
            : "=r"(nx), "=r"(ny), "=r"(nz));
        __asm__ volatile (
            "ctc2 %0, $5\n\t"
            "ctc2 %1, $6\n\t"
            "ctc2 %2, $7"
            : : "r"(nx), "r"(ny), "r"(nz));

        __asm__ volatile (
            ".set noreorder\n\t"
            "mtc2 %0, $0\n\t"
            "mtc2 %0, $1\n\t"
            "nop\n\t"
            "nop\n\t"
            "c2 0x180001\n\t"
            ".set reorder"
            : : "r"(0));
        rotation = k_gtmenu_identity_rot_mat;
        nx = rotation[10] >> shift;
        nz = rotation[1034] >> shift;
        nx &= 0xffff;
        GTE_MFC2(14, c_sxy);
        __asm__ volatile (
            ".set noreorder\n\t"
            "mtc2 %0, $0\n\t"
            "mtc2 %1, $1\n\t"
            "nop\n\t"
            "nop\n\t"
            "c2 0x180001\n\t"
            ".set reorder"
            : : "r"(nx), "r"(nz));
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
            __asm__ volatile (
                ".set noreorder\n\t"
                "mtc2 %0, $0\n\t"
                "mtc2 %1, $1\n\t"
                "nop\n\t"
                "nop\n\t"
                "c2 0x180001\n\t"
                ".set reorder"
                : : "r"(nx), "r"(nz));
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
            __asm__ volatile ("lwl %0, %1" : "=r"(ot_next) : "m"(((char *)ot_disc)[2]));
            SWL_OFF(sh, ot_disc, 2);
            __asm__ volatile ("swl %0, %1" : : "r"(ot_next), "m"(((char *)pkt)[2]) : "memory");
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

extern struct MenuCarRequest g_gtmenu_showroom_car_req;
void *garage_get_car(int slot_index);
int garage_get_current_car(void);
void car_preview_set_color_gtmenu(int car_slot, int color_idx);
struct MenuCarRequest;
int car_preview_open_gtmenu(struct MenuCarRequest *request, struct CarPreviewViewportRect r, int racing_mod, int load_flags);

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
        request->entry = entry->code;
        request->index = car->code & 0xfff;
        car_preview_open_gtmenu((struct MenuCarRequest *)request, *rect, car->racing_modification != 0, 0);
        car_preview_set_color_gtmenu(0, car->code >> 12);
        g_gtmenu_showroom_car_shine = car->dirt;
#if defined(VERSION_US)
        car_logo_load(entry->code);
#elif defined(VERSION_EU)
        car_logo_load(entry->code);
#else
        car_logo_load(entry->code);
#endif
    }
}

void car_preview_set_dirt(int dirt_level)
{
    g_gtmenu_showroom_car_shine = dirt_level;
}
