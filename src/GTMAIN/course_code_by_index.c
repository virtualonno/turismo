#include "gtmain_internal.h"

extern int g_gtmain_sysdat_course_keys;

int course_code_by_index(int index)
{
    return (int)(packed_str_at((char *)g_gtmain_sysdat_course_keys, index) + 1);
}
