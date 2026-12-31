#include "../gtmain_internal.h"
#include "../gtmain_data_externs.h"


int course_name_by_index(int course_index)
{
    return (int)(packed_str_at((char *)g_gtmain_sysdat_course_names, course_index) + 1);
}
