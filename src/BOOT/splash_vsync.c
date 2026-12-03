/* The splash's vsync hook: waits for the next vertical blank. */
#include <sys/types.h>
#include <libetc.h>
#include "boot_internal.h"

int splash_vsync(void)
{
    return VSync(0);
}

unsigned char g_boot_cd_sector_buf[0x800];
char g_boot_cd_dir_path_buf[0x7c];
unsigned int g_boot_cd_read_rem;
