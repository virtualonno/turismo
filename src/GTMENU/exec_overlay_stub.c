#include <sys/types.h>
#include <libapi.h>
#include "gt_crt.h"

int exec_image(u_long *src, u_long stack) __asm__("exec_overlay_stub");
#include "common_exec_image.inl"

/* Run exec_overlay_stub from a copy on this stack, so it can load the executable image over this program. */
extern int g_gtmenu_exec_stack_top;
int exec_overlay_stub();

int exec_overlay_image(int image)
{
    int stub[64];

    EnterCriticalSection();
    FlushCache();
    crt_memcpy((int)&stub, (int)exec_overlay_stub, 0x100);
    return ((int (*)())(int)&stub)(image, g_gtmenu_exec_stack_top);
}
