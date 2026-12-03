/* Sets up the pair of ordering tables, len entries each, and clears both. */
#include "boot_internal.h"

enum {
    BOOT_OT_INIT_CLEAR_BOTH = 2
};

void ot_init(int ot0, int ot1, int len)
{
    ot_pool_init(ot0, ot1, len);
    ot_clear_disp(BOOT_OT_INIT_CLEAR_BOTH);
}
