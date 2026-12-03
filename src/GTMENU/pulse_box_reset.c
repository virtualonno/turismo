#include "gt_crt.h"
#include "gtmenu_internal.h"

extern char g_gtmenu_default_pulse_state[];

void pulse_box_reset(void)
{
    crt_memset((int)g_gtmenu_default_pulse_state, 0, 4);
}
