/* Copies a PS-X EXE image to its load address and starts it with BIOS Exec. */
#include "system/system_decls.h"
#include <kernel.h>
#include "hw/psx_intrinsics.h"

typedef int (*PsxBiosExecFn)(struct EXEC *, int, int);

/* Runs from a copy on the stack, as the image overwrites this program. */
int exec_image(u_long *src, u_long stack)
{
    struct XF_HDR head;
    u_long *p;
    u_long *q;
    int n;
    /* kept: ABI - PS1 BIOS call ABI A0(0x43) requires dispatch pointer in $t2 ($10). */
    register PsxBiosExecFn bios __asm__("$10");

    p = src;
    q = (u_long *)&head;
    for (n = sizeof(head); n > 0; n -= 4) {
        *q++ = *p++;
    }
    q = (u_long *)head.exec.t_addr;
    p = src + 0x800 / sizeof(u_long);
    for (n = head.exec.t_size; n > 0; n -= 4) {
        *q++ = *p++;
    }
    bios = (int (*)(struct EXEC *, int, int))PSX_BIOS_A0_ADDR;
    head.exec.s_addr = stack;
    head.exec.s_size = 0;
    PSX_SET_BIOS_CALL_A0_43();
    return bios(&head.exec, 1, 0);
}
