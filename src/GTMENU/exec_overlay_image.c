/* Run exec_image from a copy on this stack, so it can load the executable image over this program. */
#include "exec_image.h"
#include <libapi.h>
#include "gt_crt.h"

extern int g_gtmenu_exec_stack_top;

int exec_overlay_image(int image)
{
    int stub[64];

    EnterCriticalSection();
    FlushCache();
    crt_memcpy(stub, exec_image, sizeof(stub));
    return ((ExecImage *)stub)((u_long *)image, g_gtmenu_exec_stack_top);
}
