#include "gtmain_internal.h"

extern int g_gtmain_sysdat_course_names;

int course_name_by_index(int course_index)
{
    return packed_str_at(g_gtmain_sysdat_course_names, course_index) + 1;
}
