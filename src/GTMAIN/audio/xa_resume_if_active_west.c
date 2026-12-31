#include "gt_config.h"
#include "../gtmain_domain_decls.h"
#include "../gtmain_internal.h"
#if GT_LOCALE_WEST
void xa_resume_if_active(void)
{
    if (g_gtmain_xa_track_start_lba != 0) {
        xa_resume();
    }
}
#endif
