#include <sys/types.h>
#include <libapi.h>
#include "gt_crt.h"
#include "gtos_internal.h"

int exec_image(u_long *src, u_long stack) __asm__("exec_trampoline");
#include "common_exec_image.inl"

/* Runs a loaded program image: copies the exec trampoline onto the stack and calls it there with the image and the stack top. */
extern int k_gtos_exe_chain_stack_top;
int exec_trampoline();

int exec_boot_image(void *image)
{
    int trampoline[64];

    EnterCriticalSection();
    FlushCache();
    crt_memcpy(trampoline, exec_trampoline, sizeof(trampoline));
    return ((int (*)())trampoline)(image, k_gtos_exe_chain_stack_top);
}
