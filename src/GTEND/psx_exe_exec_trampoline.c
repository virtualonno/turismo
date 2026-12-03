#include <sys/types.h>
#include <libapi.h>
#include "gt_crt.h"
#include "gtend_internal.h"

int exec_image(u_long *src, u_long stack) __asm__("psx_exe_exec_trampoline");
#include "common_exec_image.inl"

/* Starts a PS-X EXE image held in memory.  The loader runs from a copy on
   the stack, as the image's text is copied over this program's own. */

extern int k_gtend_exec_stack_addr;
int psx_exe_exec_trampoline();

int psx_exe_launch(int image)
{
    int code[64];

    EnterCriticalSection();
    FlushCache();
    crt_memcpy(code, psx_exe_exec_trampoline, 0x100);
    return ((int (*)())code)(image, k_gtend_exec_stack_addr);
}
