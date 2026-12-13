/* Runs a loaded program image: copies the exec trampoline onto the stack and calls it there with the image and the stack top. */
#include "exec_image.h"
#include <libapi.h>
#include "gt_crt.h"
#include "gtos_internal.h"

extern void *k_gtos_exe_chain_stack_top;

int exec_boot_image(void *image)
{
    int trampoline[64];

    EnterCriticalSection();
    FlushCache();
    crt_memcpy(trampoline, exec_image, sizeof(trampoline));
    return ((ExecImage *)trampoline)(image, (u_long)k_gtos_exe_chain_stack_top);
}
