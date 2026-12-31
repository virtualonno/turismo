#include "gt_config.h"
#include "../gtmain_internal.h"
#include "license_description.h"
#include "license_test_info.h"
#include "../gtmain_data_externs.h"
/* License test description display and scroll limit. */


int license_description_scroll_limit(int *lines);

void draw_license_test_description(void)
{
    const struct LicenseTestInfo *test;
    int text;

    test = current_license_test();
#if GT_LOCALE_WEST
    text = test->test_index;
#else
    text = (int)test->description;
#endif
#if GT_LOCALE_US
    draw_license_briefing_screen(g_gtmain_us_ot_cur_prio2_hud, (int)g_gtmain_us_str_license_at, (int)(g_gtmain_us_str_license_at + 302), text);
    g_gtmain_license_desc_scroll_max = license_description_scroll_limit(text);
#elif GT_LOCALE_EU
    draw_license_briefing_screen(g_gtmain_eu_ot_cur_prio2_hud, (int)g_gtmain_eu_str_license_at, (int)(g_gtmain_eu_str_license_at + 302), text);
    g_gtmain_license_desc_scroll_max = license_description_scroll_limit(text);
#else
    draw_license_briefing_screen(g_gtmain_ot_cur_prio2_hud, (int)g_gtmain_transmission_at, (int)g_gtmain_transmission_mt, text);
    g_gtmain_license_desc_scroll_max = license_description_scroll_limit(text);
#endif
}

int draw_license_transmission_select(void)
{
    int text;
    int limit;

    text = current_license_test()->transmission_briefing;
#if GT_LOCALE_US
    draw_license_briefing_screen(g_gtmain_us_ot_cur_prio2_hud, (int)g_gtmain_us_str_license_at, (int)(g_gtmain_us_str_license_at + 302), text);
    limit = license_description_scroll_limit(text);
    g_gtmain_license_desc_scroll_max = limit;
#elif GT_LOCALE_EU
    draw_license_briefing_screen(g_gtmain_eu_ot_cur_prio2_hud, (int)g_gtmain_eu_str_license_at, (int)(g_gtmain_eu_str_license_at + 302), text);
    limit = license_description_scroll_limit(text);
    g_gtmain_license_desc_scroll_max = limit;
#else
    draw_license_briefing_screen(g_gtmain_ot_cur_prio2_hud, (int)g_gtmain_transmission_at, (int)g_gtmain_transmission_mt, text);
    limit = license_description_scroll_limit(text);
    g_gtmain_license_desc_scroll_max = limit;
#endif
    return limit;
}

struct MenuGlyphCache;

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
