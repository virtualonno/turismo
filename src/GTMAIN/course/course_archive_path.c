#include "gt_crt.h"
#include "../gtmain_internal.h"

int course_archive_path(void)
{
    return crt_getenv((int)"course.file");
}
