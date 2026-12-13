/* Runs a loaded program image: copies the exec trampoline onto the stack and calls it there with the image and the stack top. */
#include <sys/types.h>
#include <libapi.h>
#include "gt_crt.h"
#include "gtos_internal.h"

extern void *k_gtos_exe_chain_stack_top;
int exec_image();

int exec_boot_image(void *image)
{
    int trampoline[64];

    EnterCriticalSection();
    FlushCache();
    crt_memcpy(trampoline, exec_image, sizeof(trampoline));
    return ((int (*)())trampoline)(image, k_gtos_exe_chain_stack_top);
}
