/* Run exec_image from a copy on this stack, so it can load the executable image over this program. */
#include <sys/types.h>
#include <libapi.h>
#include "gt_crt.h"

extern int g_gtmenu_exec_stack_top;
int exec_image();

int exec_overlay_image(int image)
{
    int stub[64];

    EnterCriticalSection();
    FlushCache();
    crt_memcpy((int)&stub, (int)exec_image, 0x100);
    return ((int (*)())(int)&stub)(image, g_gtmenu_exec_stack_top);
}
