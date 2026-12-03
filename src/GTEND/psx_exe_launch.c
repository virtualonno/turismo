/* Starts a PS-X EXE image held in memory.  The loader runs from a copy on
   the stack, as the image's text is copied over this program's own. */
#include <sys/types.h>
#include <libapi.h>
#include "gt_crt.h"
#include "gtend_internal.h"

extern int k_gtend_exec_stack_addr;
int exec_image();

int psx_exe_launch(int image)
{
    int code[64];

    EnterCriticalSection();
    FlushCache();
    crt_memcpy(code, exec_image, 0x100);
    return ((int (*)())code)(image, k_gtend_exec_stack_addr);
}
