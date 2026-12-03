#include <sys/types.h>
#include <libapi.h>
#include "gt_crt.h"
#include "gtmain_internal.h"

int exec_image(u_long *src, u_long stack) __asm__("exec_psx_buffer");
#include "common_exec_image.inl"

/* Runs the PS-X EXE image at exe: copies exec_psx_buffer onto the stack, so the
   copy survives the image loading over this program, and calls the copy. */
extern int k_gtmain_exec_stack_top;
int exec_psx_buffer();

int exec_overlay_from_stack(int exe)
{
    int code[64];

    EnterCriticalSection();
    FlushCache();
    crt_memcpy((int)code, (int)exec_psx_buffer, 0x100);
    return ((int (*)())code)(exe, k_gtmain_exec_stack_top);
}
