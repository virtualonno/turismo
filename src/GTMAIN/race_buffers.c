#include "gt_config.h"
#include <sys/types.h>
#include <libetc.h>
#include <libgte.h>
#include <libgpu.h>
#include "gtmain_internal.h"
#include "car_view.h"
#include "race_camera.h"
#include "ordering_table.h"
#include "split_mode.h"
#include "game_mode.h"

static RECT upper_buffer_rect = { 0, 0, 320, 240 };
static RECT lower_buffer_rect = { 0, 240, 320, 240 };
char g_gtmain_mirror_outer_frame_rect[8] = { 0, 0, 0, 0, 109, 0, 31, 0 };
char g_gtmain_mirror_inner_frame_rect[8] = { 1, 0, 1, 0, 108, 0, 30, 0 };

void blank_display(void)
{
    VSync(0);
    video_set_disp_mask(0);
    video_apply_draw_env(0);
    ClearImage(&upper_buffer_rect, 0, 0, 0);
    DrawSync(0);
    ClearImage(&lower_buffer_rect, 0, 0, 0);
    DrawSync(0);
}

extern char g_gtmain_race_ot_buf_0[];
extern char g_gtmain_race_ot_buf_1[];
extern char g_gtmain_race_prim_pool_1[];

void init_race_buffers(void)
{
    ot_init_buffers((unsigned long *)g_gtmain_race_ot_buf_0, (unsigned long *)g_gtmain_race_ot_buf_1, 0x20c8);
    prim_buf_init(g_gtmain_race_prim_pool_0, g_gtmain_race_prim_pool_1, 0x20000);
    build_course_fog_lut(*(unsigned char *)&current_course);
}

extern struct OtNode g_gtmain_ot_node_prio1_overlay, g_gtmain_ot_node_prio5_world, g_gtmain_ot_node_prio2_hud, g_gtmain_ot_node_prio4_mirror, g_gtmain_ot_node_prio6_bg;
extern int replay_mode, frame_rate_mode;
extern char g_gtmain_session_settings[];
extern char g_gtmain_car_slots[];
extern char g_gtmain_p1_pad_state[], g_gtmain_p2_pad_state[];

extern void camera_set_mode(void *car, RaceCamera *cam, unsigned int mode);

void init_race_display(void)
{
    int mode;

    g_gtmain_ot_node_prio1_overlay.prio = 1;
    g_gtmain_ot_node_prio1_overlay.len = 1;
    ot_register(&g_gtmain_ot_node_prio1_overlay);
    g_gtmain_ot_node_prio2_hud.prio = 2;
    g_gtmain_ot_node_prio2_hud.len = 2;
    ot_register(&g_gtmain_ot_node_prio2_hud);
    g_gtmain_ot_node_prio4_mirror.prio = 4;
    g_gtmain_ot_node_prio4_mirror.len = 0x1062;
    ot_register(&g_gtmain_ot_node_prio4_mirror);
    g_gtmain_ot_node_prio5_world.prio = 5;
    g_gtmain_ot_node_prio5_world.len = 0x1060;
    ot_register(&g_gtmain_ot_node_prio5_world);
    g_gtmain_ot_node_prio6_bg.prio = 6;
    g_gtmain_ot_node_prio6_bg.len = 2;
    ot_register(&g_gtmain_ot_node_prio6_bg);
    ot_begin_frame(2);
#if GT_LOCALE_WEST
    load_font_page(5);
#else
    font_init_alias(5);
#endif
    load_race_tims();

    g_gtmain_split_screen_flag = SPLIT_NONE;
    g_gtmain_mirror_render_enable = 1;
    g_gtmain_prestart_gear_select = 0;
    if (!replay_mode) {
        switch (g_gtmain_active_event_kind) {
        case GAME_MODE_TIME_TRIAL:
            if ((unsigned char)g_gtmain_session_settings[0] == 1)
                break;
            /* fallthrough */
        case GAME_MODE_SPECIAL_EVENT:
            g_gtmain_prestart_gear_select = 1;
            choice_box_init_transmission();
            break;
        case GAME_MODE_2P_BATTLE:
            g_gtmain_split_screen_flag = SPLIT_HALVES;
            break;
        }
    }

    switch (g_gtmain_active_event_kind) {
    case GAME_MODE_TIME_TRIAL:
        if (frame_rate_mode >= 2)
            break;
        /* fallthrough */
    case GAME_MODE_2P_BATTLE:
    case GAME_MODE_LICENSE:
    case GAME_MODE_SPECIAL_EVENT:
        g_gtmain_mirror_render_enable = 0;
        break;
    }

    {
        char *p0 = g_gtmain_p1_camera_state;
        char *q0 = g_gtmain_car_slots;
        char *p1, *q1;
        init_camera(p0, q0, g_gtmain_p1_pad_state);
        p1 = p0 + sizeof(RaceCamera);
        q1 = q0 + 3380;
        init_camera(p1, q1, g_gtmain_p2_pad_state);
        mode = 2;
        if (replay_mode) {
#if GT_LOCALE_WEST
            if (g_gtmain_active_event_kind != GAME_MODE_2P_BATTLE) {
                ((RaceCamera *)p0)->hide_hud = 1;
                ((RaceCamera *)p1)->hide_hud = 1;
            }
#else
            ((RaceCamera *)p0)->hide_hud = 1;
            ((RaceCamera *)p1)->hide_hud = 1;
#endif
            mode = 1;
        }
        camera_set_mode(q0, p0, mode);
        camera_set_mode(q1, p1, mode);
    }
    set_license_orbit_camera();
}
