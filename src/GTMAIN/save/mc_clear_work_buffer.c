#include "gt_crt.h"
#include "memcard/mc_screen_state.h"


void mc_clear_save_buffer(void)
{
    crt_memset((int)g_gtmain_menu_work_area, 0, 0x1f000);
}
