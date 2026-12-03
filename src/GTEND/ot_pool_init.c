/* Sets up the primitive pool over two ordering tables and clears both. */
#include "gtend_internal.h"

enum {
    GTEND_OT_INIT_CLEAR_BOTH = 2
};

void ot_pool_init(unsigned long *ot_buf0, unsigned long *ot_buf1, unsigned int limit)
{
    ot_pool_setup(ot_buf0, ot_buf1, limit);
    disp_clear_ot(GTEND_OT_INIT_CLEAR_BOTH);
}
