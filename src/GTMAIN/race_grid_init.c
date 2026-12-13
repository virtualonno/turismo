#include <stdio.h>

#ifndef offsetof
#define offsetof(type, member) ((unsigned long)&((type *)0)->member)
#endif
#include "car_physics.h"
#include "clear_ot.h"
#include "gt_crt.h"
#include "input_stream.h"
#include "race_entry.h"
#include "replay_session_state.h"
#include "region.h"
#include "vector_math.h"
#include "gtmain_internal.h"

int car_model_front_overhang(struct CarSlotData *data);
int *course_grid_pos(int slot);
int course_grid_angle(void);
int update_course_sector(int sector, int *pos);

void place_car_on_grid(CarSlot *car, int grid_slot, int course)
{
    int stack_pad[2]; /* kept: preserves the 48-byte stack frame without a volatile scalar */
    int d;
    int i;
    int s;
    int c;
    long long sx;
    long long sz;
    car->pose[0].pos = *(Vec3i *)course_grid_pos(grid_slot);
    car->pose[0].rot.vy = course_grid_angle();
    car->pose[0].rot.vx = 0;
    car->pose[0].rot.vz = 0;
    if (car->data != 0) {
        d = car_model_front_overhang(car->data);
        i = (unsigned short)car->pose[0].rot.vy & 0xfff;
        s = gt_sin_tbl[i];
        sx = (long long)d * s;
        c = gt_cos_tbl[i];
        sz = (long long)d * c;
        car->pose[0].pos.x -= sx >> 12;
        car->pose[0].pos.z -= sz >> 12;
    }
    car->track_pos = update_course_sector(course, &car->pose[0].pos.x);
}

enum {
    FPS_MODE_30 = 0,
    FPS_MODE_60 = 1,
    FPS_MODE_2P = 2
};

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
    Vec3i pos;
    short before_yaw_padding;
    unsigned short yaw;
    unsigned char after_yaw_padding[64];
    Vec3i pos_save;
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

typedef struct {
    RaceInitPlayerRecord player[2];
} RacePlayers;

extern int g_gtmain_replay_flag_alias;
extern int g_gtmain_fps_mode_alias;
extern int g_gtmain_frame_rate_alias;
extern int g_gtmain_phys_dt_fixed;
extern signed char g_gtmain_start_countdown_enable;
extern short start_countdown_seconds;
extern short start_countdown_frames;
extern char g_gtmain_session_settings[];
extern unsigned char g_gtmain_active_event_kind;
extern short g_gtmain_finish_phase_timer;
extern short g_gtmain_finish_phase;
extern short g_gtmain_active_car_count;
extern int g_gtmain_entry1_model_ptr;
extern unsigned char g_gtmain_replay_primary_input_stream[];
extern unsigned char g_gtmain_replay_ghost_input_stream[];
extern char g_gtmain_car_slots[];
extern unsigned char g_gtmain_car_specs[];
extern char g_gtmain_player_car_records[];
static unsigned short k_gtmain_car_init_ctrl_flags[4] = { 0, 3, 1, 0 };
extern short gt_sin_tbl[];
extern short gt_cos_tbl[];
extern short g_gtmain_total_entrant_slots;

void clear_distance_checkpoint_times(void);
void clear_ots(int target);
void load_race_params(void);
void apply_game_mode_settings(void);
int grid_course_sector(void);
void car_model_half_extents(char *model, char *out);
struct Tachometer;
void update_car_render_pose(CarSlot *car);
void init_tachometer(struct Tachometer *tach);
void init_race_cars(void);
void load_championship_points(void);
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
    clear_ots(CLEAR_OT_BOTH);

    switch (g_gtmain_fps_mode_alias) {
    case FPS_MODE_60:
        g_gtmain_frame_rate_alias = FPS_FULL;
        g_gtmain_phys_dt_fixed = PHYS_DT_FULL;
        break;
    case FPS_MODE_30:
    case FPS_MODE_2P:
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
        event_kind = *(unsigned char *)&g_gtmain_active_event_kind;
        g_gtmain_finish_phase_timer = inactive_timer;
        session = (unsigned char *)g_gtmain_session_settings;
        if (!session) {
            session = (unsigned char *)g_gtmain_session_settings;
        }
        g_gtmain_finish_phase = 0;
        if (event_kind == 4 && session[offsetof(GameState, car.id)] == 1 && session[offsetof(GameState, car.colour)] == 6) {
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
        car->f920 = ((RaceInitEntry *)((char *)g_gtmain_race_entries + entry_offset))->model;
        car->f924 = ((RaceInitEntry *)((char *)g_gtmain_race_entries + entry_offset))->f04;
        car->f926 = ((RaceInitEntry *)((char *)g_gtmain_race_entries + entry_offset))->f06;
        car_model_half_extents(car->f920, g_gtmain_car_specs + spec_offset);
        place_car_on_grid(car, ((RaceInitEntry *)((char *)g_gtmain_race_entries + entry_offset))->grid_slot, grid_sector);

        switch (i) {
        case 0:
            {
                car->f01c = g_gtmain_replay_primary_input_stream;
                reset_car_buffer(g_gtmain_replay_primary_input_stream, mode);
                slot_p = &((RacePlayers *)g_gtmain_player_car_records)->player[0].ctrl_idx;
                if (!slot_p) {
                    slot_p = &((RacePlayers *)g_gtmain_player_car_records)->player[0].ctrl_idx;
                }
                tbl_idx = slot_p[0];
                assist_mode = slot_p[1];
                extra_ctrl = slot_p[2];
                odometer = ((RaceInitPlayerRecord *)(slot_p - offsetof(RaceInitPlayerRecord, ctrl_idx)))->odometer;
                ctrl_type = (mode == 1) ? 5 : 2;
                ghost_flag = 0;
                driver_kind = 1;
            }
            break;
        case 1:
            {
                slot_p = &((RacePlayers *)g_gtmain_player_car_records)->player[1].ctrl_idx;
                if (!slot_p) {
                    slot_p = &((RacePlayers *)g_gtmain_player_car_records)->player[1].ctrl_idx;
                }
                tbl_idx = slot_p[0];
                assist_mode = slot_p[1];
                extra_ctrl = slot_p[2];
                odometer = ((RaceInitPlayerRecord *)(slot_p - offsetof(RaceInitPlayerRecord, ctrl_idx)))->odometer;
                switch (((GameState *)g_gtmain_session_settings)->sub) {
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
                    if (g_gtmain_replay_flag_alias == 1 || g_gtmain_fps_mode_alias == FPS_MODE_60) {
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
            car->f91c = ((RaceInitEntry *)((char *)g_gtmain_race_entries + off))->car_id;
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
            car->f91c = ((RaceInitEntry *)((char *)g_gtmain_race_entries + off))->car_id;
        }
    }

    sort_race_standings();
}

extern char g_gtmain_car0_phys_state[];
extern int g_gtmain_replay_primary_physics_opt;
void car_set_drive_modes(CarPhys *car, int physics_mode, int control_mode, int trans_mode);

void set_player_transmission(int trans_mode)
{
    car_set_drive_modes((CarPhys *)g_gtmain_car0_phys_state, -1, -1, trans_mode);
    g_gtmain_car0_trans_mode = trans_mode;
    *(char *)&g_gtmain_replay_primary_physics_opt = trans_mode;
}

/* Closing the input streams of the cars players drive. */


void finish_input_recording(void)
{
    int i;
    CarSlot *car;

    for (i = 0; i < g_gtmain_active_car_count; i++) {
        car = &((CarSlot *)g_gtmain_car_slots)[i];
        switch (car->ctrl_type) {
        case CAR_CTRL_PLAYER1:
        case CAR_CTRL_PLAYER2:
            input_stream_finish(car->input);
            break;
        }
    }
}

void finalize_race_session(void)
{
    if (replay_mode != 1) {
        finish_input_recording();
        save_player_car_record();
        save_championship_points();
    }
}

void setting_save_list_input_us(char *label)
{
    int i;
    printf("%s - point:", label);
    for (i = 0; i < 6; i++) {
        printf(" %d", g_gtmain_champ_points[i]);
    }
    printf("\n");
}

void print_championship_ranks(char *label)
{
    int i;
    printf("%s - point:", label);
    for (i = 0; i < 6; i++) {
        printf(" %d", g_gtmain_grid_order_map[i]);
    }
    printf("\n");
}

void clear_championship_points(void)
{
    int i;

    crt_memset(g_gtmain_champ_points, 0, 6 * sizeof(*g_gtmain_champ_points));
    for (i = 0; i < 6; i++) {
        g_gtmain_grid_order_map[i] = i;
    }
    setting_save_list_input_us("Clear");
}

extern unsigned short g_gtmain_champ_points[];

void load_championship_points(void)
{
    int i;

    for (i = 0; i < g_gtmain_total_entrant_slots; i++) {
        ((CarSlot *)g_gtmain_car_slots)[i].champ_points = g_gtmain_champ_points[i];
    }
    setting_save_list_input_us("Load");
}


void save_championship_points(void)
{
    int i;

    if ((*(int *)g_gtmain_session_settings & 0xffff00) == 0x10300) {
        for (i = 0; i < g_gtmain_total_entrant_slots; i++) {
            g_gtmain_champ_points[i] = ((CarSlot *)g_gtmain_car_slots)[i].champ_points;
        }
        setting_save_list_input_us("Save");
    }
}

void promote_player_rank_slot(void)
{
    int v = g_gtmain_grid_order_map[0];
    if (v != 0) {
        int i;
        g_gtmain_grid_order_map[0] = 0;
        for (i = 1; i < 6; i++) {
            if (g_gtmain_grid_order_map[i] < v) {
                g_gtmain_grid_order_map[i]++;
            }
        }
    }
}

struct ChampionshipCarSpecCopy {
    short data[193];
};
struct ChampionshipRaceEntryCopy {
    int data[19];
};
extern short g_gtmain_ai_car_packed_ids[6];
extern unsigned char g_gtmain_grid_order_map[6];

void reorder_championship_grid(void)
{
    struct ChampionshipCarSpecCopy saved_car_specs[6];
    struct ChampionshipRaceEntryCopy saved_race_entries[6];
    short saved_champ_points[6];
    short saved_ai_car_ids[6];
    int i;
    print_championship_ranks("PrevRank");
    promote_player_rank_slot();
    print_championship_ranks("PostRank");
    crt_memcpy(saved_car_specs, g_gtmain_car_specs, sizeof(saved_car_specs));
    crt_memcpy(saved_race_entries, g_gtmain_race_entries, sizeof(saved_race_entries));
    crt_memcpy(saved_champ_points, g_gtmain_champ_points, sizeof(saved_champ_points));
    crt_memcpy(saved_ai_car_ids, g_gtmain_ai_car_packed_ids, sizeof(saved_ai_car_ids));
    setting_save_list_input_us("PrevAdj");
    for (i = 0; i < 6; i++) {
        int dst = g_gtmain_grid_order_map[i];
        ((struct ChampionshipCarSpecCopy *)g_gtmain_car_specs)[dst] = saved_car_specs[i];
        ((struct ChampionshipRaceEntryCopy *)g_gtmain_race_entries)[dst] = saved_race_entries[i];
        g_gtmain_champ_points[dst] = saved_champ_points[i];
        if (i != 0) {
            g_gtmain_ai_car_packed_ids[dst - 1] = saved_ai_car_ids[i - 1];
        }
    }
    setting_save_list_input_us("PostAdj");
}
