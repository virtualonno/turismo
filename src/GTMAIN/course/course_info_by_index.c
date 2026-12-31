#include "../gtmain_internal.h"
#include "../gtmain_data_externs.h"


int course_info_by_index(int course_idx)
{
    return (course_idx << 4) + g_gtmain_sysdat_course_info;
}
