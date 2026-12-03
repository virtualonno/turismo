/* Verify memory-card save payload checksum over 0x6ba4 bytes.
 * Taikenban GTMENU.EXE (0x80011770) logs this check as
 * "LOAD-SECURE:MEMORY=0x%lX, FILE=0x%lX\n". */
#include "garage_save.h"
#include "gtmenu_internal.h"

int save_checksum_ok(unsigned char *save)
{
    return ((GarageSave *)save)->checksum == compute_state_checksum(save, (unsigned long)&((GarageSave *)0)->checksum);
}
