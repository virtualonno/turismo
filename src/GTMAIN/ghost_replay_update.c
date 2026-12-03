#include "gt_crt.h"
#include "gtmain_internal.h"

extern unsigned char g_gtmain_replay_ghost_valid_count;
extern char g_gtmain_car1_spec[];

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_us_race_finished_flag;
#include <stdio.h>
#endif

void update_ghost_replay(unsigned int ntotal)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    unsigned int total;
    unsigned char count;

    if (g_gtmain_us_race_finished_flag == 0) {
        return;
    }
    total = *(unsigned int *)g_gtmain_replay_ghost_buf;
    count = g_gtmain_replay_ghost_valid_count;
    if (ntotal >= total && count != 0) {
        return;
    }
    printf("ntotal = %08X, total = %08X, count = %d\n", ntotal, total, count);
#else
    if (ntotal == 0 && g_gtmain_replay_ghost_valid_count != 0) {
        return;
    }
#endif
    crt_memcpy(g_gtmain_replay_ghost_buf, g_gtmain_replay_primary_buf, 9044);
    crt_memcpy(g_gtmain_car1_spec, g_gtmain_car1_spec - 386, 386);
    reset_loaded_cars();
}

extern char g_gtmain_car_param_db_buf[];

void init_ghost_car_spec(int start_kind)
{
    int timing;

    timing = g_gtmain_race_display_timing_0[0];
    if (timing == 0) {
        init_race_car_specs((int)g_gtmain_car_param_db_buf, start_kind, 1, 3);
        reset_loaded_course();
    }
}

static struct {
    short frame;
    short timing[3];
} s_race_display_state = { 0, { 0, 0, 0 } };

void reset_loaded_cars(void)
{
    s_race_display_state.timing[0] = 0;
}

asm("\t.globl race_display\n"
    "race_display = s_race_display_state\n"
    "\t.globl g_gtmain_race_display_timing_0\n"
    "g_gtmain_race_display_timing_0 = s_race_display_state + 2\n"
    "\t.globl g_gtmain_race_display_img_ready\n"
    "g_gtmain_race_display_img_ready = s_race_display_state + 4\n");
extern const char k_gtmain_license_ia_demo_id[], k_gtmain_license_a_demo_id[], k_gtmain_license_b_demo_id[];
const char *k_gtmain_license_demo_id_table[3] = { k_gtmain_license_b_demo_id, k_gtmain_license_a_demo_id, k_gtmain_license_ia_demo_id };
