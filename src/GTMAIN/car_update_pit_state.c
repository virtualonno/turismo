#include "car_physics.h"
#include "gtmain_internal.h"
struct PitLaneNode {
    int f0;
    int f4;
    int f8;
    int fc;
    int f10;
    int course_dist;
    int f18;
    int f1c;
    int f20;
    int f24;
};

struct PitLaneTable {
    int count;
    struct PitLaneNode entries[1];
};

typedef struct {
    int before_pit_padding[6];
    struct PitLaneTable *pit;
} CourseLineTbl;

struct PitStateWheel {
    unsigned char before_wear_padding[0x18];
    int wear;
    unsigned char pad1c[0x28];
};

struct PitStateCar {
    unsigned char lead_padding[0x0c];
    unsigned short f0c;
    unsigned char pad0e[0x2a];
    short f38;
    unsigned char f3a;
    unsigned char pad3b[0x55];
    struct PitStateWheel wheels[4];
    unsigned char after_wheels_padding[0x4f9];
    signed char f699;
    unsigned char pad69a[5];
    signed char pit_marker_idx;
    unsigned char drive_mode;
    unsigned char after_drive_mode_padding;
    unsigned char collision_flags;
    unsigned char before_speed_padding[0x19];
    int f6bc;
    int side_speed;
    unsigned char after_side_speed_padding[0x48];
    unsigned int course_dist;
    unsigned char after_course_dist_padding[0x98];
    unsigned char race_finished;
    unsigned char before_pedal_flags_padding[5];
    unsigned char f7ae;
};

extern int g_gtmain_tire_temp_max;
#if defined(VERSION_US) || defined(VERSION_EU)
extern int g_gtmain_tire_temp_cold_min;
#endif
extern signed char g_gtmain_pit_menu_stage_flag;
extern short g_gtmain_race_lap_limit;
extern int *g_gtmain_track_nodes_ptr;
extern int g_gtmain_frame_rate_alias;
extern CourseLineTbl *g_gtmain_course_line_tbl_ptr;

int car_set_drive_mode(CarPhys *car, int mode);
void car_mark_finished(void *car);

void car_update_pit_state(struct PitStateCar *car, int cur_dist, int prev_dist)
{
    struct PitLaneTable *pit = g_gtmain_course_line_tbl_ptr->pit;
    int track_len;
    int count;
    struct PitLaneNode *entries;
    int lap_done;

    if (pit == 0) {
        return;
    }

    track_len = *g_gtmain_track_nodes_ptr;
    count = pit->count;
    entries = pit->entries;

    if (cur_dist < track_len / 2) {
        cur_dist += track_len;
    }
    if (prev_dist < track_len / 2) {
        prev_dist += track_len;
    }

    if (car->f0c != 0) {
        car_set_notice((int)car, 11, 0);
    }

    if (car->f3a & 1) {
        if (car->f699 == 2 || car->drive_mode != DRIVE_RACE || (car->f3a & 0x10) == 0) {
            return;
        }
        /* Between pit-lane inner markers; crossing the exit-side marker backward forces pit-out. */
        if (entries[3].course_dist < cur_dist && cur_dist < entries[count - 2].course_dist) {
            if (entries[count - 3].course_dist < prev_dist && entries[count - 3].course_dist >= cur_dist) {
                car_set_drive_mode((int)car, DRIVE_PIT_OUT);
                car_set_notice((int)car, 12, g_gtmain_frame_rate_alias * 2);
                return;
            }
            if ((car->f6bc < -5690 || car->f6bc > 5690 || car->side_speed < -5690 || car->side_speed > 5690) && car->collision_flags == 0) {
                car_set_notice((int)car, 2, 0);
            }
        }
        return;
    }

    if (car->f699 != 0 && (car->f3a & 8) == 0) {
        return;
    }

    lap_done = 0;
    if (g_gtmain_race_lap_limit != 0) {
        int lim = g_gtmain_race_lap_limit;
        int lap = car->f38;
        if ((car->course_dist < ((unsigned int)*g_gtmain_track_nodes_ptr >> 1) ? lap >= lim + 1 : lap >= lim) && (car->f3a & 2) == 0) {
            lap_done = 1;
        }
    }

    switch (car->drive_mode) {
    case DRIVE_PIT_IN:
        if (lap_done != 0) {
            car_set_drive_mode((int)car, DRIVE_PIT_OUT);
            car_set_notice((int)car, 8, g_gtmain_frame_rate_alias * 2);
            return;
        }
        if (g_gtmain_tire_temp_max == 0) {
            car_set_drive_mode((int)car, DRIVE_PIT_OUT);
            car_set_notice((int)car, 9, g_gtmain_frame_rate_alias * 2);
            return;
        }
        {
            int target = entries[car->pit_marker_idx].course_dist - 0x140000;
            if (prev_dist < target && cur_dist >= target) {
                if (car->f6bc <= 0x1e8fb) {
                    car_set_drive_mode((int)car, DRIVE_PIT_STOP);
                } else {
                    car_set_drive_mode((int)car, DRIVE_PIT_OUT);
                    if (lap_done == 0) {
                        car_set_notice((int)car, 7, g_gtmain_frame_rate_alias * 2);
                    }
                }
                return;
            }
        }
        if (lap_done == 0 && g_gtmain_tire_temp_max != 0) {
            car_set_notice((int)car, 10, 0);
        }
        if (car->f699 == 0 && (car->f3a & 0x10) == 0) {
            car_set_drive_mode((int)car, DRIVE_RACE);
            car_set_notice((int)car, 0, 0);
        }
        break;

    case DRIVE_PIT_STOP:
        if (car->f0c == 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
            int worn = 0;
            int i;
            int target;
            for (i = 0; i < 4; i++) {
                if (car->wheels[i].wear != g_gtmain_tire_temp_cold_min) {
                    worn++;
                }
            }
            target = entries[car->pit_marker_idx].course_dist;
            if (worn != 0 && prev_dist < target && cur_dist >= target) {
                car_reset((int)car);
                if (g_gtmain_pit_menu_stage_flag != 0) {
                    car->f0c = 1;
                } else {
                    car->f0c = g_gtmain_frame_rate_alias * 5;
                    car_set_notice((int)car, 11, 0);
                }
            } else if (cur_dist >= target + 0x10000) {
                car_set_drive_mode((int)car, DRIVE_PIT_OUT);
                car->f3a &= 0xfb;
            }
#else
            int target = entries[car->pit_marker_idx].course_dist;
            if (prev_dist < target && cur_dist >= target) {
                car_reset((int)car);
                if (g_gtmain_pit_menu_stage_flag != 0) {
                    car->f0c = 1;
                } else {
                    car->f0c = g_gtmain_frame_rate_alias * 5;
                    car_set_notice((int)car, 11, 0);
                }
            } else if (cur_dist >= target + 0x10000) {
                car_set_drive_mode((int)car, DRIVE_PIT_OUT);
                car->f3a &= 0xfb;
            }
#endif
        } else if (car->f0c == g_gtmain_frame_rate_alias) {
            car_reset_tires((CarPhys *)car);
        }
        break;

    case DRIVE_PIT_OUT:
        if (car->f699 == 0 && (car->f3a & 0x10) == 0 && cur_dist < track_len) {
            car_set_drive_mode((int)car, DRIVE_RACE);
            car_set_notice((int)car, 0, 0);
        }
        {
            int exit_dist, warn_dist;
            /* AI and finished cars release one marker later than active players. */
            if (car->f699 != 0 || car->race_finished != 0) {
                exit_dist = entries[count - 1].course_dist;
                warn_dist = entries[count - 2].course_dist;
            } else {
                exit_dist = entries[count - 2].course_dist;
                warn_dist = entries[count - 3].course_dist;
            }
            if (prev_dist < exit_dist && cur_dist >= exit_dist) {
                if (car->race_finished == 0) {
                    car_set_drive_mode((int)car, DRIVE_RACE);
                    if (lap_done == 0) {
                        car_set_notice((int)car, 6, g_gtmain_frame_rate_alias * 2);
                    }
                } else {
                    car_mark_finished(car);
                }
                car->f3a &= 0xf7;
            } else if (cur_dist >= warn_dist) {
                if (lap_done == 0) {
                    if ((car->f7ae & 0xf) == 15) {
                        car_set_notice((int)car, 5, 0);
                    } else {
                        car_set_notice((int)car, 4, 0);
                    }
                }
            } else if (lap_done == 0 && g_gtmain_tire_temp_max != 0) {
                car_set_notice((int)car, 10, 0);
            }
        }
        break;

    default:
        if ((car->f699 == 0 && (car->f3a & 0x10) == 0) || (car->f699 != 0 && lap_done != 0)) {
            return;
        }
        {
            int t;
            if (car->f699 != 0) {
                t = entries[0].course_dist;
            } else {
                t = entries[1].course_dist;
            }
            if (prev_dist < t && cur_dist >= t) {
                car_set_drive_mode((int)car, DRIVE_PIT_IN);
                return;
            }
        }
        if ((car->f3a & 0x10) != 0 && car->f699 != 0 && prev_dist < entries[1].course_dist && cur_dist >= entries[1].course_dist) {
            car_set_drive_mode((int)car, DRIVE_PIT_IN);
        }
        break;
    }
}
