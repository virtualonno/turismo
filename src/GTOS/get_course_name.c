#include "gt_config.h"
#include "system_dat.h"
#if GT_LOCALE_JP
/* Course name: entry N of the length-prefixed course name list, past its length byte. */
char *pstr_skip(char *p, int count);

int get_course_name(int course)
{
    return (int)(pstr_skip(GTOS_SYSTEM_DAT->course_names, course) + 1);
}
#endif
