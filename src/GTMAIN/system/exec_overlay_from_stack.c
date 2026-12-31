/* Runs the PS-X EXE image at exe: copies exec_image onto the stack, so the
   copy survives the image loading over this program, and calls the copy. */
#include "system/system_decls.h"
#include <libapi.h>
#include "gt_crt.h"
#include "../gtmain_internal.h"
#include "math/math_decls.h"


int exec_overlay_from_stack(int exe)
{
    int code[64];

    EnterCriticalSection();
    FlushCache();
    crt_memcpy(code, exec_image, sizeof(code));
    return ((ExecImage *)code)((u_long *)exe, (u_long)k_gtmain_exec_stack_top);
}
