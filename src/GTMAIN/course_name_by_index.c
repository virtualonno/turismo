#include "gtmain_internal.h"

extern int g_gtmain_sysdat_course_names;

int course_name_by_index(int course_index)
{
    return (int)(packed_str_at((char *)g_gtmain_sysdat_course_names, course_index) + 1);
}
