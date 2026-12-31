#include "gt_config.h"
#include "gt_crt.h"
#include "../gtmenu_data_externs.h"
#if GT_LOCALE_WEST
#if GT_LOCALE_EU
#define DEFAULT_PULSE_STATE g_gtmenu_eu_default_pulse_state
#else
#define DEFAULT_PULSE_STATE g_gtmenu_us_default_pulse_state
#endif

void pulse_box_reset_west(void)
{
    crt_memset((int)DEFAULT_PULSE_STATE, 0, 4);
}
#endif
