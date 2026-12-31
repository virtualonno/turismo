/* Verify memory-card save payload checksum over 0x6ba4 bytes. */
#include "../garage_save.h"
#include "../gtmenu_internal.h"

int save_checksum_ok(unsigned char *save)
{
    return ((GarageSave *)save)->checksum == compute_state_checksum(save, (unsigned long)&((GarageSave *)0)->checksum);
}
