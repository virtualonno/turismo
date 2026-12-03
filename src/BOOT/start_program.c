/* Starts the next program from the image loaded at src. */
#include <sys/types.h>
#include <libapi.h>
#include "gt_crt.h"
#include "boot_internal.h"
static int program_stack = 0x801fff00;
int exec_image();

void start_program(char *src)
{
    int code[64];

    EnterCriticalSection();
    FlushCache();
    crt_memcpy(code, exec_image, sizeof(code));
    ((void (*)())code)(src, program_stack);
}
