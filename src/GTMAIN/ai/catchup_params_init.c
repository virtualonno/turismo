#include "gt_config.h"
#include "../gtmain_internal.h"
#include "race/race_decls.h"


asm(".extern g_gtmain_ai_base_handicap_q12, 4");

#if GT_LOCALE_WEST
#define CATCHUP_BASE_HANDICAP_ENABLED() ((g_gtmain_boost_and_tire_tune_bytes[0] * g_gtmain_ai_handicap_global_scale) / 100)
#define CATCHUP_BASE_HANDICAP_DEFAULT() (g_gtmain_ai_handicap_global_scale)
#else
#define CATCHUP_BASE_HANDICAP_ENABLED() ((g_gtmain_boost_and_tire_tune_bytes[0] << 12) / 100)
#define CATCHUP_BASE_HANDICAP_DEFAULT() (0x1000)
#endif

void catchup_params_init(int enable)
{
    if (enable) {
        g_gtmain_catchup_boost_start_gap = g_gtmain_catchup_boost_cfg[1] << 16;
        g_gtmain_catchup_boost_peak_gap = g_gtmain_catchup_boost_cfg[2] << 16;
        g_gtmain_catchup_boost_max_q12 = (g_gtmain_catchup_boost_cfg[0] << 12) / 100;
        g_gtmain_ai_lead_slowdown_start_gap = g_gtmain_boost_and_tire_tune_bytes[4] << 16;
        g_gtmain_ai_lead_slowdown_peak_gap = g_gtmain_boost_and_tire_tune_bytes[5] * 10 << 16;
        g_gtmain_ai_lead_slowdown_max_q12 = (g_gtmain_boost_and_tire_tune_bytes[3] << 12) / 100;
        g_gtmain_ai_trail_boost_start_gap = g_gtmain_boost_and_tire_tune_bytes[7] << 16;
        g_gtmain_ai_trail_boost_peak_gap = g_gtmain_boost_and_tire_tune_bytes[8] * 10 << 16;
        g_gtmain_ai_trail_boost_max_q12 = (g_gtmain_boost_and_tire_tune_bytes[6] << 12) / 100;
        g_gtmain_ai_base_handicap_q12 = CATCHUP_BASE_HANDICAP_ENABLED();
    } else {
        g_gtmain_catchup_boost_start_gap = 0;
        g_gtmain_catchup_boost_peak_gap = 0;
        g_gtmain_catchup_boost_max_q12 = 0;
        g_gtmain_ai_lead_slowdown_start_gap = 0;
        g_gtmain_ai_lead_slowdown_peak_gap = 0;
        g_gtmain_ai_lead_slowdown_max_q12 = 0;
        g_gtmain_ai_trail_boost_start_gap = 0;
        g_gtmain_ai_trail_boost_peak_gap = 0;
        g_gtmain_ai_trail_boost_max_q12 = 0;
        g_gtmain_ai_base_handicap_q12 = CATCHUP_BASE_HANDICAP_DEFAULT();
    }
}
int g_gtmain_catchup_boost_max_q12 = 819;
int g_gtmain_catchup_boost_start_gap = 0xa0000;
int g_gtmain_catchup_boost_peak_gap = 0x140000;
int g_gtmain_ai_lead_slowdown_max_q12 = 409;
int g_gtmain_ai_lead_slowdown_start_gap = 0xa0000;
int g_gtmain_ai_lead_slowdown_peak_gap = 0x320000;
int g_gtmain_ai_trail_boost_max_q12 = 409;
int g_gtmain_ai_trail_boost_start_gap = 0x320000;
int g_gtmain_ai_trail_boost_peak_gap = 0x640000;
int g_gtmain_ai_base_handicap_q12 = 0x1000;
