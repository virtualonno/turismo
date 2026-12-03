#include "region.h"
#include "gt_crt.h"

typedef struct {
    int x, y, z;
} RaceInitPos;

typedef struct {
    short f00;
    short f02;
    short f04;
    short f06;
    short f08;
    short f0a;
    short pad0c[6];
} RaceInitWheelPose;

typedef struct {
    short lead_reserved;
    short before_axial_reserved;
    short f04;
    short tail_reserved;
} RaceInitModelWheel;

typedef struct {
    unsigned char before_wheels_padding[16];
    RaceInitModelWheel wheels[4];
} RaceInitCarModel;

typedef struct {
    unsigned char lead_padding[12];
    int f00c;
    short f010;
    short after_entry_padding;
    int f014;
    short f018;
    short f01a;
    void *f01c;
    int f020;
    int before_phys_padding;
    unsigned char f028[428];
    short front_half_track;
    short rear_half_track;
    unsigned char after_track_padding[1128];
    short f640;
    short f642;
    short between_wheel_radii_padding[2];
    short f648;
    short f64a;
    unsigned char pad64c[396];
    int travel_distance;
    unsigned char pad7dc[24];
    RaceInitWheelPose wheels[4];
    unsigned char after_wheels_padding[88];
    signed char f8ac;
    signed char f8ad;
    unsigned char pad8ae[6];
    RaceInitPos pos;
    short before_yaw_padding;
    unsigned short yaw;
    unsigned char after_yaw_padding[64];
    RaceInitPos pos_save;
    int f910;
    int f914;
    int f918;
    int f91c;
    RaceInitCarModel *f920;
    unsigned short f924;
    unsigned short f926;
    short f928;
    short f92a;
    unsigned char pad92c[1032];
} RaceInitCarSlot;

typedef struct {
    unsigned short car_id;
    unsigned char color;
    unsigned char grid_slot;
    unsigned short f04;
    unsigned short f06;
    RaceInitCarModel *model;
    unsigned char tail_padding[64];
} RaceInitEntry;

typedef struct {
    unsigned char before_rpm_padding[49];
    unsigned char redline_rpm_100;
    unsigned char max_rpm_100;
    unsigned char tail_padding[335];
} RaceInitCarSpec;

typedef struct {
    unsigned char before_odometer_padding[90];
    unsigned short odometer;
    unsigned char ctrl_idx;
    unsigned char assist_mode;
    unsigned char extra_ctrl;
    unsigned char tail_padding;
} RaceInitPlayerRecord;

extern int g_gtmain_replay_flag_alias;
extern int g_gtmain_fps_mode_alias;
extern int g_gtmain_frame_rate_alias;
extern int g_gtmain_phys_dt_fixed;
extern signed char g_gtmain_start_countdown_enable;
extern short start_countdown_seconds;
extern short start_countdown_frames;
extern char g_gtmain_session_settings[];
extern int g_gtmain_active_event_kind;
extern short g_gtmain_finish_phase_timer;
extern short g_gtmain_finish_phase;
extern short g_gtmain_active_car_count;
extern int g_gtmain_entry1_model_ptr;
extern unsigned char g_gtmain_replay_primary_input_stream[];
extern unsigned char g_gtmain_replay_ghost_input_stream[];
extern char g_gtmain_car_slots[];
extern char g_gtmain_race_entries[];
extern char g_gtmain_car_specs[];
extern char g_gtmain_player_car_records[];
static unsigned short k_gtmain_car_init_ctrl_flags[4] = { 0, 3, 1, 0 };
extern short gt_sin_tbl[];
extern short gt_cos_tbl[];
extern short g_gtmain_total_entrant_slots;

void clear_distance_checkpoint_times(void);
void clear_ots(int);
void load_race_params(void);
void apply_game_mode_settings();
int grid_course_sector(void);
void car_model_half_extents(char *model, char *out);
void place_car_on_grid();
void reset_car_buffer(char *buf, int keep);
void car_init();
void update_car_render_pose();
void init_tachometer();
void init_race_cars(void);
void load_championship_points();
void sort_race_standings(void);

void init_race_state(void)
{
    int mode;
    short *sin_t = gt_sin_tbl;
    short *cos_t = gt_cos_tbl;
    int grid_sector;
    int i;
    RaceInitCarSlot *car;

    mode = g_gtmain_replay_flag_alias;
    clear_distance_checkpoint_times();
    clear_ots(2);

    switch (g_gtmain_fps_mode_alias) {
    case 1:
        g_gtmain_frame_rate_alias = FPS_FULL;
        g_gtmain_phys_dt_fixed = PHYS_DT_FULL;
        break;
    case 0:
    case 2:
        g_gtmain_frame_rate_alias = FPS_HALF;
        g_gtmain_phys_dt_fixed = PHYS_DT_HALF;
        break;
    }

    {
        short s = (g_gtmain_start_countdown_enable != 0) ? START_COUNTDOWN : 0;
        start_countdown_seconds = s;
        start_countdown_frames = s * g_gtmain_frame_rate_alias;
    }

    load_race_params();
    apply_game_mode_settings();

    {
        int inactive_timer = -1;
        int event_kind;
        unsigned char *session;
        /* kept: o1_sched_hf base-address sharing barrier */
        event_kind = *(unsigned char *)&g_gtmain_active_event_kind;
        g_gtmain_finish_phase_timer = inactive_timer;
        __asm__ volatile ("" : "=r"(session) : "0"((unsigned char *)g_gtmain_session_settings), "r"(event_kind));
        g_gtmain_finish_phase = 0;
        if (event_kind == 4 && session[4] == 1 && session[5] == 6) {
            g_gtmain_active_car_count = 2;
            g_gtmain_entry1_model_ptr = 0;
        }
    }

    grid_sector = grid_course_sector();

    for (i = 0; i < g_gtmain_active_car_count; i++) {
        int odometer;
        int flag_bit;
        int tbl_idx;
        int assist_mode;
        int extra_ctrl;
        int ctrl_type;
        int driver_kind;
        int ghost_flag;
        unsigned char *slot_p;
        int entry_offset;
        int spec_offset;
        car = &((RaceInitCarSlot *)g_gtmain_car_slots)[i];

        crt_memset(car, 0, sizeof(RaceInitCarSlot));
        flag_bit = 1;
        entry_offset = i * sizeof(RaceInitEntry);
        spec_offset = i * sizeof(RaceInitCarSpec);
        car->f010 = i;
        car->f020 = -1;
        car->f920 = ((RaceInitEntry *)(g_gtmain_race_entries + entry_offset))->model;
        car->f924 = ((RaceInitEntry *)(g_gtmain_race_entries + entry_offset))->f04;
        car->f926 = ((RaceInitEntry *)(g_gtmain_race_entries + entry_offset))->f06;
        car_model_half_extents(car->f920, g_gtmain_car_specs + spec_offset);
        place_car_on_grid(car, ((RaceInitEntry *)(g_gtmain_race_entries + entry_offset))->grid_slot, grid_sector);

        switch (i) {
        case 0:
            {
                car->f01c = g_gtmain_replay_primary_input_stream;
                reset_car_buffer(g_gtmain_replay_primary_input_stream, mode);
                slot_p = &((RaceInitPlayerRecord *)g_gtmain_player_car_records)[0].ctrl_idx;
                /* kept: o1_sched_hf folds base without barrier into 4 separate lui/lbu loads */
                __asm__ ("" : "=r"(slot_p) : "0"(slot_p));
                tbl_idx = slot_p[0];
                assist_mode = slot_p[1];
                extra_ctrl = slot_p[2];
                odometer = ((RaceInitPlayerRecord *)(slot_p - (sizeof(RaceInitPlayerRecord) - 4)))->odometer;
                ctrl_type = (mode == 1) ? 5 : 2;
                ghost_flag = 0;
                driver_kind = 1;
            }
            break;
        case 1:
            {
                slot_p = &((RaceInitPlayerRecord *)g_gtmain_player_car_records)[1].ctrl_idx;
                /* kept: o1_sched_hf folds base without barrier into 4 separate lui/lbu loads */
                __asm__ ("" : "=r"(slot_p) : "0"(slot_p));
                tbl_idx = slot_p[0];
                assist_mode = slot_p[1];
                extra_ctrl = slot_p[2];
                odometer = ((RaceInitPlayerRecord *)(slot_p - (sizeof(RaceInitPlayerRecord) - 4)))->odometer;
                switch (((unsigned char *)g_gtmain_session_settings)[1]) {
                case 2:
                    car->f01c = g_gtmain_replay_ghost_input_stream;
                    reset_car_buffer(g_gtmain_replay_ghost_input_stream, mode);
                    ctrl_type = (mode == 1) ? 5 : 3;
                    ghost_flag = 0;
                    driver_kind = 2;
                    break;
                case 1:
                    car->f01c = g_gtmain_replay_ghost_input_stream;
                    reset_car_buffer(g_gtmain_replay_ghost_input_stream, 1);
                    ctrl_type = 6;
                    ghost_flag = 1;
                    driver_kind = 3;
                    if (g_gtmain_replay_flag_alias == 1 || g_gtmain_fps_mode_alias == 1) {
                        flag_bit = 0;
                    }
                    break;
                case 4:
                    flag_bit = 0;
                    tbl_idx = -4;
                    goto zero_ctrl;
                default:
                    tbl_idx = -2;
                    goto zero_ctrl;
                }
            }
            break;
        default:
            tbl_idx = -2;
        zero_ctrl:
            ghost_flag = 0;
            assist_mode = 0;
            extra_ctrl = 0;
            odometer = 0;
            ctrl_type = 0;
            driver_kind = 0;
            break;
        }

        car->f018 = ctrl_type;
        car->f01a = driver_kind;
        car->f00c |= flag_bit;

        if (tbl_idx >= 0) {
            tbl_idx = k_gtmain_car_init_ctrl_flags[tbl_idx];
        } else {
            tbl_idx = -tbl_idx;
        }

        {
            int off = i * sizeof(RaceInitEntry);
            car->f91c = ((RaceInitEntry *)(g_gtmain_race_entries + off))->car_id;
        }
        car_init(
            car->f028,
            &((RaceInitCarSpec *)g_gtmain_car_specs)[i],
            car->f014,
            car->pos.x >> 4,
            car->pos.z >> 4,
            sin_t[car->yaw & 0xfff],
            cos_t[car->yaw & 0xfff],
            tbl_idx,
            assist_mode,
            ghost_flag,
            extra_ctrl
        );

        car->travel_distance = (int)(((long long)odometer * 600000) >> 12);

        if (car->f920 != 0) {
            RaceInitModelWheel *wp = car->f920->wheels;
            int j;
            for (j = 0; j < 4; j++, wp++) {
                int inv_radius;
                int wheel_radius;
                int half_track;
                if ((j & 2) == 0) {
                    wheel_radius = car->f640;
                    inv_radius = car->f648;
                    half_track = car->front_half_track;
                } else {
                    wheel_radius = car->f642;
                    inv_radius = car->f64a;
                    half_track = car->rear_half_track;
                }
                if ((j & 1) == 0) {
                    half_track = -half_track;
                }
                {
                    int w_div = (inv_radius << 12) / wheel_radius;
                    int wheel_z = wp->f04;
                    car->wheels[j].f00 = half_track;
                    car->wheels[j].f02 = 0;
                    car->wheels[j].f08 = wheel_radius;
                    car->wheels[j].f04 = wheel_z;
                    car->wheels[j].f0a = w_div;
                }
            }
        }

        update_car_render_pose(car);
        car->pos_save = car->pos;
        car->f910 = 0;
        car->f914 = 0;
        car->f918 = 0;
        car->f8ac = -1;
        car->f8ad = -1;
        {
            int tach_spec_offset = i * sizeof(RaceInitCarSpec);
            car->f928 = ((RaceInitCarSpec *)(g_gtmain_car_specs + tach_spec_offset))->redline_rpm_100 * 100;
            car->f92a = ((RaceInitCarSpec *)(g_gtmain_car_specs + tach_spec_offset))->max_rpm_100 * 100;
        }
        init_tachometer(&car->f928);
    }

    init_race_cars();
    load_championship_points();

    for (; i < g_gtmain_total_entrant_slots; i++) {
        car = &((RaceInitCarSlot *)g_gtmain_car_slots)[i];
        crt_memset(car, 0, sizeof(RaceInitCarSlot));
        car->f010 = i;
        {
            int off = i * sizeof(RaceInitEntry);
            car->f91c = ((RaceInitEntry *)(g_gtmain_race_entries + off))->car_id;
        }
    }

    sort_race_standings();
}
