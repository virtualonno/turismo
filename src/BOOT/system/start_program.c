/* Starts the next program from the image loaded at src. */
#include "system/system_decls.h"
#include <libapi.h>
#include "cd/cd_decls.h"
#include "graphics/ordering_table.h"
#include "gt_crt.h"
#include "../boot_internal.h"
static int program_stack = 0x801fff00;

void start_program(char *src)
{
    int code[64];

    EnterCriticalSection();
    FlushCache();
    crt_memcpy(code, exec_image, sizeof(code));
    ((ExecImage *)code)((u_long *)src, program_stack);
}

struct OtPool g_boot_ot_pool_state;
struct Toc g_boot_cd_toc_entries[104];
