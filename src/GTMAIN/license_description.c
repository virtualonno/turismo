#include "license_description.h"
#include "license_test_info.h"
/* License test description display and scroll limit. */


extern signed char g_gtmain_license_desc_scroll_max;
void draw_license_briefing_screen(int ot, int at_label, int mt_label, int desc_text);

#ifdef VERSION_US
extern int g_gtmain_us_ot_cur_prio2_hud;
extern char g_gtmain_us_str_license_at[];
int license_description_scroll_limit_west(int desc_id);
#elif defined(VERSION_EU)
extern int g_gtmain_eu_ot_cur_prio2_hud;
extern char g_gtmain_eu_str_license_at[];
int license_description_scroll_limit_west(int desc_id);
#else
extern const char g_gtmain_transmission_at[4], g_gtmain_transmission_mt[4];
extern void *g_gtmain_ot_cur_prio2_hud;
int license_description_scroll_limit(int *lines);
#endif

void draw_license_test_description(void)
{
    const struct LicenseTestInfo *test;
    int text;

    test = current_license_test();
#if defined(VERSION_US) || defined(VERSION_EU)
    text = test->test_index;
#else
    text = (int)test->description;
#endif
#ifdef VERSION_US
    draw_license_briefing_screen(g_gtmain_us_ot_cur_prio2_hud, (int)g_gtmain_us_str_license_at, (int)(g_gtmain_us_str_license_at + 302), text);
    g_gtmain_license_desc_scroll_max = license_description_scroll_limit_west(text);
#elif defined(VERSION_EU)
    draw_license_briefing_screen(g_gtmain_eu_ot_cur_prio2_hud, (int)g_gtmain_eu_str_license_at, (int)(g_gtmain_eu_str_license_at + 302), text);
    g_gtmain_license_desc_scroll_max = license_description_scroll_limit_west(text);
#else
    draw_license_briefing_screen(g_gtmain_ot_cur_prio2_hud, (int)g_gtmain_transmission_at, (int)g_gtmain_transmission_mt, text);
    g_gtmain_license_desc_scroll_max = license_description_scroll_limit(text);
#endif
}


#ifdef VERSION_US
extern int g_gtmain_us_ot_cur_prio2_hud;
extern char g_gtmain_us_str_license_at[];
int license_description_scroll_limit_west(int desc_id);
#elif defined(VERSION_EU)
extern int g_gtmain_eu_ot_cur_prio2_hud;
extern char g_gtmain_eu_str_license_at[];
int license_description_scroll_limit_west(int desc_id);
#else
extern const char g_gtmain_transmission_at[4], g_gtmain_transmission_mt[4];
extern void *g_gtmain_ot_cur_prio2_hud;
int license_description_scroll_limit(int *lines);
#endif

int draw_license_transmission_select(void)
{
    int text;
    int limit;

    text = current_license_test()->transmission_briefing;
#ifdef VERSION_US
    draw_license_briefing_screen(g_gtmain_us_ot_cur_prio2_hud, (int)g_gtmain_us_str_license_at, (int)(g_gtmain_us_str_license_at + 302), text);
    limit = license_description_scroll_limit_west(text);
    g_gtmain_license_desc_scroll_max = limit;
#elif defined(VERSION_EU)
    draw_license_briefing_screen(g_gtmain_eu_ot_cur_prio2_hud, (int)g_gtmain_eu_str_license_at, (int)(g_gtmain_eu_str_license_at + 302), text);
    limit = license_description_scroll_limit_west(text);
    g_gtmain_license_desc_scroll_max = limit;
#else
    draw_license_briefing_screen(g_gtmain_ot_cur_prio2_hud, (int)g_gtmain_transmission_at, (int)g_gtmain_transmission_mt, text);
    limit = license_description_scroll_limit(text);
    g_gtmain_license_desc_scroll_max = limit;
#endif
    return limit;
}

extern short g_gtmain_finish_phase;
extern char g_gtmain_car_staging_buf_1[];
void glyph_cache_flush(void *cache);

enum {
    LIC_DESC_PHASE_BRIEFING = 1,
    LIC_DESC_PHASE_TRANS_SELECT = 2
};

void upload_license_preview_image(void)
{
    if (g_gtmain_finish_phase == LIC_DESC_PHASE_BRIEFING || g_gtmain_finish_phase == LIC_DESC_PHASE_TRANS_SELECT) {
        glyph_cache_flush(&g_gtmain_car_staging_buf_1[0x18000]);
    }
}
