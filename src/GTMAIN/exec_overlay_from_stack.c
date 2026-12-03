/* Runs the PS-X EXE image at exe: copies exec_image onto the stack, so the
   copy survives the image loading over this program, and calls the copy. */
#include <sys/types.h>
#include <libapi.h>
#include "gt_crt.h"
#include "gtmain_internal.h"

extern unsigned int k_gtmain_exec_stack_top;
int exec_image();

int exec_overlay_from_stack(int exe)
{
    int code[64];

    EnterCriticalSection();
    FlushCache();
    crt_memcpy((int)code, (int)exec_image, 0x100);
    return ((int (*)())code)(exe, k_gtmain_exec_stack_top);
}
