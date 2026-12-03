#include "gt_crt.h"

extern char g_gtmenu_jp_pulse_init_state[];

void page_pulse_reset(void)
{
    crt_memset((int)g_gtmenu_jp_pulse_init_state, 0, 4);
}
