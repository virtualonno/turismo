#include "gtmain_internal.h"

extern short g_gtmain_sysdat_course_count;

int course_count(void)
{
    int count;

    count = g_gtmain_sysdat_course_count;
    return count;
}
