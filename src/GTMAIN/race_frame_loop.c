#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "camera_setup.h"
#include "camera_view.h"
#include "frame_loop.h"
#include "game_mode.h"
#include "gt_crt.h"
#include "lap_times.h"
#include "pause_menu.h"
#include "race_camera.h"
#include "race_timing.h"
#include "split_mode.h"
#include "total_time.h"
#include "vector_math.h"
#include "psx_hw.h"
#include "gtmain_internal.h"

void begin_split_screen_frame(void)
{
    int split;

    split = g_gtmain_split_screen_flag;
    if (split != 0) {
        ot_clear_pool(0);
        prim_buf_select(0);
    }
}

void upload_license_preview_image(void);

void finish_race_frame(void)
{
    int split;

    split = g_gtmain_split_screen_flag;
    if (split != 0) {
        ot_draw(1);
    }
    if (*(unsigned char *)&g_gtmain_active_event_kind == 4) {
        upload_license_preview_image();
    }
}

extern int g_gtmain_p1_camera_hud_hide;
void draw_replay_start_captions(void);
void draw_mode_race_hud(void);
void *add_draw_area(unsigned int *ot, unsigned int offset, unsigned int top_left, unsigned int bottom_right);

void draw_race_overlay(int player)
{
    int f8;
    int y;

    f8 = *(short *)((int)&g_gtmain_p1_camera_hud_hide + player * 256 + player * 16 + player * 4);
    if (f8 == 0) {
        draw_mode_race_hud();
    } else {
        draw_replay_start_captions();
    }
    draw_pause_menu();
    y = 0 - (unsigned char)(g_gtmain_back_buffer_idx != 0) & 0xf0;
    if (player != 0) {
        y ^= 0xf0;
    }
    add_draw_area(g_gtmain_ot_cur_prio2_hud, y << 11, y << 10, (y + 239) << 10 | 319);
}

/* Draws the rear-view mirror: a 110x32 view looking back from the active camera, with the sky,
   the course and the cars behind, framed by two outlines. */

/* The first 0xb8 bytes of a camera, as camera_build_frustum, camera_build_view_rotation and
   set_camera read them. */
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
struct SkyMeshScratch;
void draw_sky_backdrop(struct SkyMeshScratch *ctx_in);
struct CourseCtx;
int draw_course_blocks(struct CourseCtx *work, unsigned int *table, int drawMode);
void *draw_rect_outline(void *ot, const void *rect, unsigned int color);
void matrix_mul(short *dst, int *lhs, int *rhs);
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
    matrix_mul(&cam.mat, &cam.mat, k_gtmain_z_flip_matrix);
    matrix_mul(&cam.mat, &base->mat, &cam.mat);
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
    add_draw_area(g_gtmain_ot_cur_prio4_mirror, buf_y << 11, buf_y << 10, (buf_y + 0xef) << 10 | 0x13f);
    view->ot = &((unsigned int *)g_gtmain_ot_cur_prio4_mirror)[4192];
    draw_sky_backdrop(view);
    draw_course_blocks(view, g_gtmain_ot_cur_prio4_mirror, 1);
    draw_mirror_cars(view, g_gtmain_ot_cur_prio4_mirror);
    draw_rect_outline(g_gtmain_ot_cur_prio4_mirror, g_gtmain_mirror_outer_frame_rect, 0);
    draw_rect_outline(g_gtmain_ot_cur_prio4_mirror, g_gtmain_mirror_inner_frame_rect, 0);
    return add_draw_area(g_gtmain_ot_cur_prio4_mirror + 0x4184, (buf_y + 14) << 11 | 0x69, (buf_y + 14) << 10 | 0x69, (buf_y + 0x2d) << 10 | 0xd6);
}

/* Race screen: draws one viewport from the active camera (sky, course, cars, smoke, rear-view
   mirror); split 1 and 2 are the halves of the split screen, 0 the whole screen. */

extern char g_gtmain_dbg_disable_track_pass[2];
extern char g_gtmain_mirror_render_enable;
struct SkyRenderScratch;
void draw_sky(struct SkyRenderScratch *ctx, int drawBuf, int view);
int camera_is_forward_bumper(void);
void draw_smoke_particles(void);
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
    set_camera(PSX_SCRATCHPAD_ADDR, cam);
    set_depth_cue(PSX_SCRATCHPAD_ADDR, 0, 0x100, 0);
    view = PSX_SCRATCHPAD_ADDR;
    h = ((MirrorView *)PSX_SCRATCHPAD_ADDR)->proj_dist;
    ofx = ((MirrorView *)PSX_SCRATCHPAD_ADDR)->ofx;
    __asm__ volatile ("ctc2 %0, $26" : : "r"(h));
    ofy = ((MirrorView *)PSX_SCRATCHPAD_ADDR)->ofy;
    __asm__ volatile ("ctc2 %0, $24" : : "r"(ofx));
    __asm__ volatile ("ctc2 %0, $25" : : "r"(ofy));
    draw_sky(PSX_SCRATCHPAD_ADDR, g_gtmain_ot_cur_prio6_bg, split);
    mask = draw_course_blocks(PSX_SCRATCHPAD_ADDR, g_gtmain_ot_cur_prio5_world, 0);
    if (g_gtmain_dbg_disable_track_pass[0] == 0) {
        draw_course_objects(PSX_SCRATCHPAD_ADDR, mask);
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
        add_draw_area(g_gtmain_ot_cur_prio6_bg + 4, x, y << 0xa, (y + 0x77 & 0x1ff) << 0xa | 0x13f);
    }
    if (g_gtmain_mirror_render_enable != 0) {
        if (camera_is_forward_bumper() != 0) {
            draw_rear_view_mirror(view);
        }
    }
}

typedef struct {
    char lead_padding[0x10];
    short value;
} ScenarioEntry;

typedef struct {
    char lead_padding[0xb4];
    ScenarioEntry *entry;
    char tail_padding[0x5c];
} ScenarioRecord;

typedef struct {
    char lead_padding[0x26];
    char ready;
} ScenarioSetupState;

extern char g_gtmain_p1_camera_state[];

struct RaceCamera *camera_leading_car_preview(void);

void draw_race_frame(void)
{
    int ready = 0;
    ScenarioRecord *scenario;

    switch (g_gtmain_split_screen_flag) {
    case SPLIT_NONE:
        g_gtmain_active_camera_ptr = (int)camera_leading_car_preview();
        draw_race_viewport(0);
        draw_race_overlay(0);
        break;
    case SPLIT_HALVES:
        scenario = (ScenarioRecord *)g_gtmain_p1_camera_state + 1;
        g_gtmain_active_camera_ptr = (int)scenario;
        draw_race_viewport(1);
        draw_race_overlay(1);
        DrawSync(0);
        ot_draw(0);
        ot_clear_pool(1);
        prim_buf_select(1);
        scenario--;
        g_gtmain_active_camera_ptr = (int)scenario;
        draw_race_viewport(2);
        ready = 1;
        break;
    case SPLIT_SHARED:
        DrawSync(0);
        ot_clear_pool(1);
        prim_buf_select(1);
#if defined(VERSION_US) || defined(VERSION_EU)
        g_gtmain_active_camera_ptr = (int)camera_leading_car_preview();
        draw_race_viewport(0);
        draw_race_overlay(0);
        ready = 1;
#else
        scenario = (ScenarioRecord *)camera_leading_car_preview();
        g_gtmain_active_camera_ptr = (int)scenario;
        draw_race_viewport(0);
        ready = 1;
        draw_race_overlay(scenario->entry->value);
#endif
        break;
    }
    ((ScenarioSetupState *)g_gtmain_scenario_setup_ptr)->ready = ready;
}

void reset_race_timing_state(void)
{
    reset_total_time();
    reset_lap_times();
    reset_total_record();
    reset_fastest_lap();
    choice_box_reset();
    reset_race_time_displays();
}

extern unsigned char g_gtmain_dbg_race_loop_flag;
extern char g_gtmain_session_settings[];
extern char g_gtmain_car_param_db_buf[0x1060];
asm("\t.extern\tg_gtmain_car_param_db_buf, 4192\n");
int run_frame_loop();

int run_race_loop(void)
{
    struct { int f0; int f4; int f8; int fc; int f10; char p14[12]; int f20; char f24; char p25[3]; } frame_loop;
    int initialized = 0;
    int result;
    int selection;
    unsigned char mode;
    unsigned char flag;

restart:
    g_gtmain_scenario_setup_ptr = (int)&frame_loop;
    crt_memset((int)&frame_loop, 0, sizeof(frame_loop));
    flag = *(unsigned char *)&g_gtmain_dbg_race_loop_flag;
    frame_loop.f10 = (int)draw_race_frame;
    frame_loop.f4 = (int)begin_split_screen_frame;
    frame_loop.f8 = (int)race_update;
    frame_loop.fc = (int)race_is_done;
    frame_loop.f20 = (int)finish_race_frame;
    frame_loop.f24 = flag;
    init_race_buffers();
    result = 3;
    init_race_display();
    init_replay_header();
#if defined(VERSION_US) || defined(VERSION_EU)
    init_license_screen();
#else
    init_license_screen();
#endif
#ifdef VERSION_WEST
    load_race_stage_assets();
#else
    load_race_stage_assets();
#endif
    reset_race_timing_state();
    init_race_state();
    begin_license_briefing();
    init_race_music();
    init_player_pads();
    init_pause_menu();
    center_race_labels();
    load_smoke_textures();
    switch (*(unsigned char *)&g_gtmain_active_event_kind) {
    case GAME_MODE_TIME_TRIAL:
    case GAME_MODE_SPECIAL_EVENT:
        if (!initialized && !replay_mode && *(unsigned char *)&g_gtmain_session_settings == 2)
            goto select;
        break;
    case GAME_MODE_CHAMPIONSHIP:
        if (*(unsigned char *)&g_gtmain_active_stage_phase == 2)
            goto select;
        break;
    }
    for (;;) {
        start_race_sound();
        init_race_buffers();
        init_race_display();
        video_set_bg_color(0, 0, 0, 0);
        video_set_vsync_interval(frame_rate_mode);
        *(char *)&g_gtmain_session_exit_code = 0;
        blank_display();
        result = run_frame_loop((int)&frame_loop);
        blank_display();
        stop_race_sound();
        stop_all_pad_vibration();
        if (result != 5)
            break;
    select:
        *(char *)&g_gtmain_pause_active = 0;
        initialized = 1;
        reset_loaded_course();
        load_carinf_db((int)g_gtmain_car_param_db_buf);
        selection = pit_menu(*(char *)&g_gtmain_pit_menu_variant);
        {
            enum {
                PIT_SEL_QUIT = -1,
                PIT_SEL_RESUME = 0,
                PIT_SEL_RETRY = 1,
                PIT_SEL_SETTINGS = 2
            };
            switch (selection) {
            case PIT_SEL_QUIT:
                result = 7;
                break;
            case PIT_SEL_RETRY:
                result = 3;
                break;
            default:
                result = 4;
                break;
            case PIT_SEL_RESUME:
            case PIT_SEL_SETTINGS:
                refresh_player_car_spec();
                load_course(*(unsigned char *)&current_course);
                load_car_banks();
                reset_player_car();
                reset_race_timing_state();
                load_smoke_textures();
                mode = *(unsigned char *)&g_gtmain_active_event_kind;
                if (mode != 1 && mode != 5)
                    continue;
                finalize_race_session();
                goto restart;
            }
        }
        break;
    }
    if (result == 7)
        championship_finish();
    finalize_race_session();
    commit_replay_times();
    return result;
}
