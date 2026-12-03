#include "gtmain_internal.h"
#include "race_camera.h"
#include "total_time.h"
#include "lap_times.h"
#include "license_test_info.h"
#include "race_ctrl.h"
#include "game_mode.h"

extern char g_gtmain_license_ui_choice;

enum {
    LIC_BRIEF_PHASE_DESC = 1,
    LIC_BRIEF_PHASE_RESULT_WAIT = 3,
    LIC_BRIEF_PHASE_DONE = 4
};

enum {
    LIC_BRIEF_CAM_ORBIT = 3
};

enum {
    LIC_BRIEF_INPUT_CONFIRM = 1,
    LIC_BRIEF_INPUT_EXIT = 2
};

void begin_license_briefing(void)
{
    if (*(unsigned char *)&g_gtmain_active_event_kind == GAME_MODE_LICENSE && replay_mode != 1) {
        *(short *)&g_gtmain_finish_phase = LIC_BRIEF_PHASE_DESC;
        *(char *)&g_gtmain_license_ui_phase = 7;
        *(char *)&g_gtmain_license_ui_choice = 0;
        *(char *)&g_gtmain_license_ui_choice_count = 2;
    }
}

extern int replay_mode;
extern char g_gtmain_p1_camera_state[];
struct LicenseEvalCarSlot;
extern char g_gtmain_car_slots[];
extern unsigned char g_gtmain_active_event_kind;
void camera_set_mode(void *car, RaceCamera *cam, unsigned int mode);

void set_license_orbit_camera(void)
{
    if (*(unsigned char *)&g_gtmain_active_event_kind == GAME_MODE_LICENSE && replay_mode != 1) {
        camera_set_mode((int)g_gtmain_car_slots, (int)g_gtmain_p1_camera_state, LIC_BRIEF_CAM_ORBIT);
    }
}

void camera_update(RaceCamera *cam);

void update_license_screen(void)
{
    int phase;
    int v2;

    *(char *)&g_gtmain_pause_active = 1;
    camera_update((int)g_gtmain_p1_camera_state);
    phase = *(short *)&g_gtmain_finish_phase;
    if (phase == LIC_BRIEF_PHASE_DONE) {
        if ((*(unsigned short *)&g_gtmain_p1_pad_pressed & 0xff0f) != 0) {
            *(char *)&g_gtmain_session_exit_code = 3;
        }
    } else {
        v2 = license_screen_input();
        switch (v2) {
        case LIC_BRIEF_INPUT_CONFIRM:
            license_screen_confirm();
            break;
        case LIC_BRIEF_INPUT_EXIT:
            license_screen_exit();
            break;
        }
    }
}

struct LicenseEvalCarSlot {
    unsigned char lead_padding[0x20];
    unsigned int f20;
    unsigned char before_phys_padding[4];
    unsigned char phys[0x38];
    short f60;
    unsigned char tail_padding[3380 - 0x62];
};
struct LicenseTimeTargets {
    unsigned int before_bronze_padding[3];
    unsigned int fc;
    unsigned int before_silver_padding[6];
    unsigned int f28;
};
extern signed char g_gtmain_license_test_outcome;
extern signed char g_gtmain_license_test_trophy;
extern short g_gtmain_finish_phase;
extern int frame_rate;
extern short g_gtmain_finish_phase_timer;
int race_ctrl_check_car(void *);

void evaluate_license_test_result(void)
{
    int res;
    struct LicenseEvalCarSlot *car;
    struct LicenseTimeTargets *lic;
    struct LicenseTestInfo *test;
    unsigned int t_silver, t_bronze, t_gold, cur;
    int medal;

    if (g_gtmain_active_event_kind != 4) {
        return;
    }
    res = g_gtmain_license_test_outcome;
    if (res != 0) {
        return;
    }
    car = (struct LicenseEvalCarSlot *)g_gtmain_car_slots;
    res = race_ctrl_check_car(car->phys);
    if (res == 0) {
        return;
    }
    lic = current_license_time_targets();
    test = current_license_test();
    t_silver = lic->f28;
    t_bronze = lic->fc;
    t_gold = test->time_limit;
    if (t_silver == 0) {
        t_silver = t_gold;
    }
    if (t_bronze == 0) {
        t_bronze = t_silver;
    }
    cur = g_gtmain_race_ctrl_state.time;
    medal = 0;
    if (t_gold < cur) {
        res = -1;
    } else if (t_silver < cur) {
        medal = 1;
    } else if (t_bronze < cur) {
        medal = 2;
    } else {
        medal = 3;
    }
    g_gtmain_license_test_outcome = res;
    g_gtmain_license_test_trophy = medal;
    if (car->f60 < 2) {
        if (medal == 0) {
            cur = 0;
        }
        car->f60 = 2;
        car->f20 = cur;
        set_total_time(cur);
        add_lap_time(cur);
    }
    g_gtmain_finish_phase = LIC_BRIEF_PHASE_RESULT_WAIT;
    g_gtmain_finish_phase_timer = *(unsigned short *)&frame_rate;
}
