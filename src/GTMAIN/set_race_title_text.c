#include "gt_crt.h"
#include "gtmain_internal.h"

extern int g_gtmain_result_course_heading_ptr;

int set_race_title_text(int title)
{
    return crt_strcpy(g_gtmain_result_course_heading_ptr, title);
}
