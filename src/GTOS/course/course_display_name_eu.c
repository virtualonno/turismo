#include "gt_config.h"
#include "../system_dat.h"
#include "../gtos_internal.h"
#if GT_LOCALE_EU

int course_display_name_eu(int course_index)
{
    return (int)(pstr_skip(GTOS_SYSTEM_DAT->course_names, course_index) + 1);
}
#endif
