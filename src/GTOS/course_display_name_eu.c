#include "gt_config.h"
#include "system_dat.h"
#if GT_LOCALE_EU
char *pstr_skip(char *p, int count);

int course_display_name_eu(int course_index)
{
    return (int)(pstr_skip(GTOS_SYSTEM_DAT->course_names, course_index) + 1);
}
#endif
