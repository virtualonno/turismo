#ifndef GT_GTMAIN_DOMAIN_DECLS_H
#define GT_GTMAIN_DOMAIN_DECLS_H

#include <sys/types.h>
#include <libgte.h>
#include "race_camera.h"
#include "course_block_types.h"
#include "car_physics.h"
#include "course_line.h"
#include "course_data.h"
#include "race_labels.h"
#include "menu_scroll.h"
#include "gtmain_internal.h"
#include "sky_model.h"
#include "setting_slider.h"
#include "tune_setting.h"
#include <libgpu.h>
#include "input/player_pad.h"
#include "ui/scroll_menu.h"

extern void camera_cycle_car(RaceCamera *cam, int buttons);
extern void camera_place_fixed(RaceCamera *cam);
extern void camera_place_preset(RaceCamera *cam);
extern void camera_place_zoom(RaceCamera *cam);
extern void camera_place_path(RaceCamera *cam);
extern int camera_distance(VECTOR *dir);
extern void camera_update_course(RaceCamera *cam);
extern void draw_course_block(CourseBlockRenderCtx *ctx, CourseBlock *obj, int lod);
extern void draw_course_block_clipped(CourseBlockRenderCtx *ctx, CourseBlock *obj, int lod);
extern void car_apply_abs(CarPhys *car);
extern void car_apply_tcs(CarPhys *car);
extern void car_start_throttle(CarPhys *car, int idx, int frames);
extern void course_line_check_braking(CarPhys *car, int unused);
extern void course_lines_init(CourseLineTbl *tbl);
extern CameraEvent *camera_event_find(int lap, int course_dist);
extern int *course_grid_pos(int slot);
extern void course_set_pointers(CourseData *data);
extern void car_update_body_pose(CarPhys *car);
extern void car_update_feedback(CarPhys *car);
extern void car_update_local_velocities(CarSlot *cars, int count);
extern void car_reset_heading(CarPhys *car);
extern void car_set_drive_modes(CarPhys *car, int physics_mode, int control_mode, int trans_mode);
extern void car_clear_proximity(CarPhys *car);
extern int car_update_proximity(CarPhys *a, CarPhys *b);
extern void car_scale_step_delta(CarPhys *car, int *delta, int factor);
extern void car_copy_corners(CarPhys *car);
extern int car_probe_wall_hits(CarPhys *car, int *out_t, int *out_idx);
extern void car_update_corners(CarPhys *car);
extern void update_car_suspensions(CarSlot *cars, int count);
extern void draw_wheel_icon(unsigned int *ot, int x, int y, CarSlot *car);
extern void car_update_ai(CarPhys *car, int ctrl, int idx);
extern void ai_catchup_boost(CarPhys *car, int lap_diff, int pos_diff);
extern struct RaceResultLabel g_gtmain_race_caption_labels[22];
extern struct RaceResultLabel g_gtmain_track_banner_labels[10];
extern struct ScrollMenu g_gtmain_license_session_menu;
extern void place_car_on_grid(CarSlot *car, int grid_slot, int course);
extern int race_ctrl_check_car(CarPhys *car);
extern void show_championship_race_result(int new_record, int rank, int unused, int final, RecordEntry *record, int laps, int lap_count, int total, int give_machine);
extern void init_sky_model(SkyModel *data);
extern int loaded_sky;
extern void setting_slider_list_draw(unsigned int *ot, SettingSliderList *list, int x, int top, int unused, int shade);
extern SettingItem g_gtmain_slider_gear_ratios[8];


struct BillboardRenderCtx;
struct CarSpec;
struct EngineCurve;
struct DynoData;
struct DynoCurve;
struct GearChart;
struct MenuGlyphCache;
struct SetupPage;
struct SetupPageMenu;
struct TabBarState;
struct MenuInput;
struct TimBlock;
struct TuneIconScrollMenu;
struct CarSlot;
struct TuneGroupMenu;
struct TransmissionCarSpec;
struct Transmission;
struct LinearCurve;
extern void battle_apply_catchup(CarPhys *other, CarPhys *car, int lap_diff, int pos_diff);
extern void car_build_transmission(struct TransmissionCarSpec *, struct Transmission *, struct EngineCurve *, int);
extern void car_mark_finished(struct CarPhys *car);
extern void car_progress_diff(CarPhys *car0, CarPhys *car1, int *lap_diff, int *progress_diff);
extern int car_set_drive_mode(struct CarPhys *car, int mode);
extern int challenge_records_draw(int ot, int base_x, int base_y, int state, int fade);
extern int challenge_records_init(void);
extern int challenge_records_update(void);
extern int change_parts_init(void);
extern int course_ranking_draw(unsigned int *ot, int x, int y, int fb_y, int alpha);
extern int course_ranking_update(void);
extern int curve_eval_i32(struct LinearCurve *, int);
extern char *draw_course_billboards(struct BillboardRenderCtx *ctx, char *poly_ptr, int count);
extern void dyno_bounds_update(struct DynoData *dyno, struct GearChart *chart, struct DynoCurve *curve);
extern void engine_build_torque_curve(struct CarSpec *car, struct EngineCurve *eng, void *ctx);
extern void font_set_spacing(int);
extern unsigned char g_gtmain_eu_active_event_kind;
extern char g_gtmain_str_menu_ghost[];
extern char g_gtmain_str_skip_qualify_prompt[];
extern char g_gtmain_str_tune_change_parts_title[];
extern struct TuneGroupMenu g_tune_group_0, g_tune_group_1, g_tune_group_2, g_tune_group_3;
extern void glyph_cache_draw_kanji(struct MenuGlyphCache *cache, unsigned short code, P_TAG *ot, unsigned int xy, unsigned int size);
extern char identity_matrix[];
extern char k_gtmain_eu_mc_exit_label[];
extern char k_gtmain_eu_mc_new_file_label[];
extern char k_gtmain_jp_qualify_entry_title[12];
extern unsigned char k_gtmain_setup_suspension_diagram_styles[8], k_gtmain_setup_engine_diagram_styles[4], k_gtmain_setup_aero_diagram_styles[4];
extern unsigned char k_gtmain_setup_suspension_slider_counts[8], k_gtmain_setup_engine_slider_counts[4], k_gtmain_setup_aero_slider_counts[4];
extern char *k_gtmain_setup_suspension_titles[6], *k_gtmain_setup_engine_titles[2], *k_gtmain_setup_aero_titles[1];
extern char k_gtmain_str_2p_versus[];
extern char k_gtmain_str_menu_replay[];
extern char k_gtmain_str_records[8];
extern char k_gtmain_str_records_ellipsis[];
extern char k_gtmain_str_save_replay[];
extern char k_gtmain_str_single_race[];
extern char k_gtmain_str_start[];
extern char k_gtmain_str_time_attack[];
extern char k_gtmain_str_try_again[];
void menu_list_draw(struct Info *out, int ot, struct MenuList *choice, int x, int y, int alpha, int flags);
extern int menu_system_done(void);
extern void menu_system_draw(void);
extern int menu_system_update(void);
extern int quick_menu_draw(int ot, int x, int y, int state, int shade);
extern int quick_menu_time_attack_init(void);
extern int quick_menu_update(void);
extern int race_grid_draw(int, int, int, int, int);
extern int race_grid_init(void);
extern int race_grid_update(void);
extern int ranking_records_init(void);
extern struct ScrollMenu replay_list_menu;
extern void set_pause_menu_items(void *table);
extern struct SetupPage setup_suspension_page, setup_engine_page, setup_aero_page;
extern void *setup_help_pages[3];
extern void setup_load_all_pages(void), menu_bgm_poll(void);
extern void setup_page_draw(int layer, struct SetupPageMenu *menu, int x, int y, int fb_y, int alpha, int flags);
extern int setup_page_select(struct SetupPage *, PadState *);
extern int tab_bar_input(struct TabBarState *, struct MenuInput *);
extern int tim_upload_block(struct TimBlock *block, int xy, int wh);
extern int time_records_draw(int layer, int x, int y, int state, int alpha);
extern int time_records_init(void);
extern int time_records_update(void);
extern char *tune_suspension_details[6], *tune_engine_details[2], *tune_aero_details[1];
extern SettingItem *tune_suspension_settings[6], *tune_engine_settings[2], *tune_aero_settings[1];
extern void tune_icon_menu_draw(int ot, struct TuneIconScrollMenu *menu, int center_x, int top_y, int screen_state, int intensity, int focused);
extern int tune_icon_menu_input(MenuCursor *, PadState *);
extern int tune_part_summary_input(void);
extern int tune_setting_draw(int ot, int origin_x, int origin_y, int screen_state, int shade);
extern int tune_setting_init(void);
extern int tune_setting_input(void);
extern int tune_setting_read(int, int);
extern int tune_setup_page(int);
extern struct SetupPage *tune_setup_pages[3];
extern void update_car_render_pose(struct CarSlot *car);
extern void xa_resume(void);
extern char g_gtmain_str_menu_records[];
extern char g_gtmain_str_menu_start[];
extern char k_gtmain_empty_label_str[];
extern char g_gtmain_pitmenu_locale_text_bank[];
extern int setup_load_front_stabilizer_west(void);
extern int setup_load_front_stabilizer(void);

#endif
