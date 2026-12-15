#include "gt_config.h"
#include "race_setup.h"
#include "gtmain_internal.h"
#include "gt_crt.h"

typedef struct {
    unsigned char screen_mode;
    unsigned char game_mode;
    unsigned char sub_mode;
    unsigned char pad_03[1];
    unsigned char event_index;
    unsigned char race_index;
} RaceSessionSettings;

int g_gtmain_car_render_sort_head = 0;

struct RaceParameters g_gtmain_default_race_params = {
    { 100, 100, 100, 100 }, { 100, 100, 100, 100 },
    { 100, 100, 100, 100 }, { 100, 100, 100, 100 },
    100, 1,
};

#if GT_LOCALE_US
unsigned char g_gtmain_us_cup_param_offsets_lo[10] = { 0, 3, 6, 10, 16, 21, 26, 29, 32, 35 };
unsigned char g_gtmain_us_cup_param_offsets_hi[7] = { 43, 46, 51, 56, 61, 62, 63 };
#define TBL_1F81C_A g_gtmain_us_cup_param_offsets_lo
#define TBL_1F81C_B g_gtmain_us_cup_param_offsets_hi
#elif GT_LOCALE_EU
unsigned char g_gtmain_eu_cup_param_offsets_lo[10] = { 0, 3, 6, 10, 16, 21, 26, 29, 32, 35 };
unsigned char g_gtmain_eu_cup_param_offsets_hi[7] = { 43, 46, 51, 56, 61, 62, 63 };
#define TBL_1F81C_A g_gtmain_eu_cup_param_offsets_lo
#define TBL_1F81C_B g_gtmain_eu_cup_param_offsets_hi
#else
unsigned char g_gtmain_jp_cup_param_offsets_lo[10] = { 0, 3, 6, 10, 16, 21, 26, 29, 32, 35 };
unsigned char g_gtmain_jp_cup_param_offsets_hi[7] = { 43, 46, 51, 56, 61, 62, 63 };
#define TBL_1F81C_A g_gtmain_jp_cup_param_offsets_lo
#define TBL_1F81C_B g_gtmain_jp_cup_param_offsets_hi
#endif
extern char g_gtmain_session_settings[];

enum {
    RACE_PARAM_KIND_ARCADE = 1,
    RACE_PARAM_KIND_GT_MODE = 2
};

int current_race_param_index(void)
{
    switch (((RaceSessionSettings *)g_gtmain_session_settings)->screen_mode) {
    case RACE_PARAM_KIND_ARCADE:
        if (((RaceSessionSettings *)g_gtmain_session_settings)->game_mode != 0) {
            return -1;
        }
        {
            int base = (((RaceSessionSettings *)g_gtmain_session_settings)->race_index << 3) + 0x40;
            return g_gtmain_course_ranking_idx + base;
        }
    case RACE_PARAM_KIND_GT_MODE:
        if (((RaceSessionSettings *)g_gtmain_session_settings)->game_mode != 3) {
            return -1;
        }
        switch (((RaceSessionSettings *)g_gtmain_session_settings)->event_index) {
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
        case 8: case 9:
            return TBL_1F81C_A[((RaceSessionSettings *)g_gtmain_session_settings)->event_index] + ((RaceSessionSettings *)g_gtmain_session_settings)->race_index;
        case 10: case 11: case 12: case 13: case 14:
            return ((RaceSessionSettings *)g_gtmain_session_settings)->event_index + 0x1c;
        case 15: case 16: case 17: case 18: case 19: case 20: case 21:
            return TBL_1F81C_B[((RaceSessionSettings *)g_gtmain_session_settings)->event_index - 15] + ((RaceSessionSettings *)g_gtmain_session_settings)->race_index;
        default:
            return -1;
        }
    default:
        return -1;
    }
}

extern unsigned char g_gtmain_catchup_boost_cfg[];

void save_default_race_params(void)
{
    crt_memcpy((int)g_gtmain_event_setup_backup, (int)g_gtmain_catchup_boost_cfg, 0x45);
}
