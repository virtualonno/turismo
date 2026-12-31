#include "../gtmain_internal.h"
#include "course/loaded_course_reset.h"

int g_gtmain_loaded_course_idx = -1;

void reset_loaded_course(void)
{
    g_gtmain_loaded_course_idx = -1;
}
