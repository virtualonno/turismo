#include "gt_config.h"
#include "gtmenu_internal.h"

extern int g_gtmenu_ot_layer0_ptr;

int get_front_ot(void)
{
    return g_gtmenu_ot_layer0_ptr;
}

extern int g_gtmenu_ot_layer1_ptr;

int get_car_preview_ot_us(void)
{
    return g_gtmenu_ot_layer1_ptr;
}

#if GT_LOCALE_US
extern int g_gtmenu_us_overlay_ot_cur;
#define OVERLAY_OT_CUR g_gtmenu_us_overlay_ot_cur
#elif GT_LOCALE_EU
extern int g_gtmenu_eu_overlay_ot_cur;
#define OVERLAY_OT_CUR g_gtmenu_eu_overlay_ot_cur
#else
extern int g_gtmenu_ot_layer2_ptr;
#define OVERLAY_OT_CUR g_gtmenu_ot_layer2_ptr
#endif

int get_ot(void)
{
    return OVERLAY_OT_CUR;
}
