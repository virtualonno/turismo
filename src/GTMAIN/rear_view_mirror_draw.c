#include "camera_setup.h"
#include "race_camera.h"
#include "vector_math.h"
#include "gtmain_internal.h"
/* Draws the rear-view mirror: a 110x32 view looking back from the active camera, with the sky,
   the course and the cars behind, framed by two outlines. */

/* The first 0xb8 bytes of a camera, as camera_build_frustum, camera_build_view_rotation and
   set_camera read them. */
#include "camera_view.h"
typedef struct {
    short viewport[60];
    Vec3i pos;
    int after_pos_padding[2];
    MATRIX mat;
    int padac[3];
} MirrorCamera;

/* The render context set_camera fills; the GTE's screen offset and projection distance. */
typedef struct {
    char lead_padding[0x18];
    int ofx;
    int ofy;
    unsigned short proj_dist;
    char before_ot_padding[0x304 - 0x22];
    unsigned int *ot;
} MirrorView;

extern char g_gtmain_mirror_outer_frame_rect[];
extern char g_gtmain_mirror_inner_frame_rect[];
extern short k_gtmain_z_flip_matrix[];
extern int g_gtmain_ot_cur_prio4_mirror;
void draw_sky_backdrop(void *ctx_in);
int draw_course_blocks(void *work, unsigned int *table, int drawMode);
void *gtmain_add_draw_area(unsigned int *ot, unsigned int offset, unsigned int top_left, unsigned int bottom_right);
int draw_rect_outline();
void gtmain_matrix_mul(short *dst, int *lhs, int *rhs);
void set_camera(RenderCtx *ctx, CameraPose *cam);

int draw_rear_view_mirror(MirrorView *view)
{
    MirrorCamera cam;
    short *vp;
    RaceCamera *base;
    Vec3i *pos;
    int buf_y;
    unsigned int h;
    int ofx;
    int ofy;

    vp = cam.viewport;
    vp[0] = 0;
    vp[1] = 0;
    vp[2] = 0x6e;
    vp[3] = 0x20;
    vp[4] = 0x37;
    vp[5] = 0x10;
    vp[6] = 0x37;
    vp[7] = 8;
    vp[8] = 8;
    camera_build_frustum(vp);
    base = (RaceCamera *)g_gtmain_active_camera_ptr;
    rotation_from_yxz((short *)&cam.mat, 0, -32, 0);
    gtmain_matrix_mul(&cam.mat, &cam.mat, k_gtmain_z_flip_matrix);
    gtmain_matrix_mul(&cam.mat, &base->mat, &cam.mat);
    pos = &base->pos;
    cam.pos.y = 0x3333;
    cam.pos.x = 0;
    cam.pos.z = 0x8000;
    rotate_vector_long(&cam.pos.x, (short *)&base->mat, &cam.pos.x);
    vector_add(&cam.pos, &cam.pos, pos);
    camera_build_view_rotation(vp, g_gtmain_camera_view_basis);
    set_camera(view, vp);
    h = view->proj_dist;
    ofx = view->ofx;
    __asm__ volatile ("ctc2 %0, $26" : : "r"(h));
    ofy = view->ofy;
    __asm__ volatile ("ctc2 %0, $24" : : "r"(ofx));
    __asm__ volatile ("ctc2 %0, $25" : : "r"(ofy));
    buf_y = -(g_gtmain_front_buffer_idx == 0) & 0xf0;
    gtmain_add_draw_area(g_gtmain_ot_cur_prio4_mirror, buf_y << 11, buf_y << 10, (buf_y + 0xef) << 10 | 0x13f);
    view->ot = (unsigned int *)(g_gtmain_ot_cur_prio4_mirror + 0x4180);
    draw_sky_backdrop(view);
    draw_course_blocks(view, g_gtmain_ot_cur_prio4_mirror, 1);
    draw_mirror_cars(view, g_gtmain_ot_cur_prio4_mirror);
    draw_rect_outline(g_gtmain_ot_cur_prio4_mirror, g_gtmain_mirror_outer_frame_rect, 0);
    draw_rect_outline(g_gtmain_ot_cur_prio4_mirror, g_gtmain_mirror_inner_frame_rect, 0);
    return gtmain_add_draw_area(g_gtmain_ot_cur_prio4_mirror + 0x4184, (buf_y + 14) << 11 | 0x69, (buf_y + 14) << 10 | 0x69, (buf_y + 0x2d) << 10 | 0xd6);
}

/* Race screen: draws one viewport from the active camera (sky, course, cars, smoke, rear-view
   mirror); split 1 and 2 are the halves of the split screen, 0 the whole screen. */

extern char g_gtmain_dbg_disable_track_pass[2];
extern char g_gtmain_mirror_render_enable;
void draw_sky(void *ctx, int drawBuf, int view);
int camera_is_forward_bumper();
void draw_smoke_particles();
void set_depth_cue(RenderCtx *ctx, int far_color, int dqa, int dqb);

void draw_race_viewport(int split)
{
    RaceCamera *cam;
    int track_pos;
    int view;
    int h;
    int ofx;
    int ofy;
    int mask;
    int y;
    int x;

    cam = (RaceCamera *)g_gtmain_active_camera_ptr;
    track_pos = cam->track_pos;
    g_gtmain_active_vis_block_idx = track_pos;
    set_camera(0x1f800000, cam);
    set_depth_cue(0x1f800000, 0, 0x100, 0);
    view = 0x1f800000;
    h = *(unsigned short *)0x1f800020;
    ofx = *(int *)0x1f800018;
    __asm__ volatile ("ctc2 %0, $26" : : "r"(h));
    ofy = *(int *)0x1f80001c;
    __asm__ volatile ("ctc2 %0, $24" : : "r"(ofx));
    __asm__ volatile ("ctc2 %0, $25" : : "r"(ofy));
    draw_sky(0x1f800000, g_gtmain_ot_cur_prio6_bg, split);
    mask = draw_course_blocks(0x1f800000, g_gtmain_ot_cur_prio5_world, 0);
    if (g_gtmain_dbg_disable_track_pass[0] == 0) {
        draw_course_objects(0x1f800000, mask);
    }
    draw_race_cars((struct RaceCarRenderPass *)view);
    draw_smoke_particles();
    if (split != 0) {
        if (cam->hide_hud == 0) {
            draw_split_hud(split - 1, cam->car);
        }
        y = 0 - (g_gtmain_back_buffer_idx == split - 1) & 0xf0;
        x = y << 0xb;
        if (split == 1) {
            y += 0x78;
            x = y << 0xb;
        }
        gtmain_add_draw_area(g_gtmain_ot_cur_prio6_bg + 4, x, y << 0xa, (y + 0x77 & 0x1ff) << 0xa | 0x13f);
    }
    if (g_gtmain_mirror_render_enable != 0) {
        if (camera_is_forward_bumper() != 0) {
            draw_rear_view_mirror(view);
        }
    }
}
