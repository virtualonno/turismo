#include "gt_crt.h"
#include "gtmain_internal.h"

#if defined(VERSION_US) || defined(VERSION_EU)
const char g_lic_class_ia[4] = "IA";
const char g_lic_class_a[4] = "A";
const char g_lic_class_b[4] = "B";
#endif
extern const char *k_gtmain_license_class_codes[3];

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_license_title_buf[];
extern char g_gtmain_str_license_prefix[];
#else
extern char g_gtmain_jp_license_title_buf[16];
asm("\t.extern\tg_gtmain_jp_license_title_buf, 16\n");
#endif

void license_set_title(void)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    crt_sprintf_gtos_alias(g_gtmain_license_title_buf, "%s/%s-%d", g_gtmain_str_license_prefix, k_gtmain_license_class_codes[g_gtmain_active_series_or_license_class], g_gtmain_active_round_or_license_test + 1);
    set_race_title_text((int)g_gtmain_license_title_buf);
#else
    crt_sprintf_gtos_alias(g_gtmain_jp_license_title_buf, "License %s-%d", k_gtmain_license_class_codes[g_gtmain_active_series_or_license_class], g_gtmain_active_round_or_license_test + 1);
    set_race_title_text((int)g_gtmain_jp_license_title_buf);
#endif
}
