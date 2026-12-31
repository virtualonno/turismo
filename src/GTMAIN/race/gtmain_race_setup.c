/* Mutable defaults copied to and from the race setup work area. */
#include "race/race_decls.h"

unsigned char g_gtmain_catchup_boost_cfg[3] = { 20, 10, 20 };
unsigned char g_gtmain_lap_record_enable = 1;

static unsigned char race_setup_defaults[68] = {
    /* Race flags and tire setup. */
    1, 1, 0, 120,
    100, 110, 130, 100, 0, 90, 10, 48, 0, 120,
    100, 110, 170, 50, 0, 90, 17, 45, 0, 140,
    100, 100, 120, 100, 0, 90, 17, 45, 0, 150,
    100, 100, 120, 50, 0, 90, 17, 45, 0, 1,
    1, 1,
    /* AI settings. */
    1, 1, 1, 0, 1, 1, 1, 2, 1, 1, 1,
    1, 1, 1, 0, 1, 1, 1, 2, 0, 0, 0,
};

asm("\t.globl g_gtmain_race_setup_block\ng_gtmain_race_setup_block = race_setup_defaults\n");

unsigned char g_gtmain_front_tire_grip_mult[4] = { 100, 100, 100, 100 };
