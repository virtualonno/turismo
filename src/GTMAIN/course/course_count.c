#include "../gtmain_internal.h"
#include "../gtmain_data_externs.h"


int course_count(void)
{
    int count;

    count = g_gtmain_sysdat_course_count;
    return count;
}
