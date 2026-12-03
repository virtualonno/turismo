/* Ordering tables: gives the OT pool its two tables and clears both. */
#include "gtmain_internal.h"

void ot_pool_init(unsigned long *ot_buf0, unsigned long *ot_buf1, unsigned int limit);

void ot_init_buffers(int ot0, int ot1, int len)
{
    ot_pool_init(ot0, ot1, len);
    clear_ots(CLEAR_OT_BOTH);
}
asm("\t.globl\tot_init_and_clear\not_init_and_clear = ot_init_buffers\n");
