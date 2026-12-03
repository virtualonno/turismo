#include "gt_crt.h"

extern char g_gtmain_menu_work_area[];

void mc_clear_save_buffer(void)
{
    crt_memset((int)g_gtmain_menu_work_area, 0, 0x1f000);
}
