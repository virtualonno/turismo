#include "gtmain_internal.h"

extern int g_gtmain_sysdat_course_count;

int course_count(void)
{
    int count;

    count = *(short *)&g_gtmain_sysdat_course_count;
    return count;
}
