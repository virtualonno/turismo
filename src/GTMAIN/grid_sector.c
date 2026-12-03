/* The course sector that holds the starting grid's origin. */
#include "gtmain_internal.h"

int grid_course_sector(void)
{
    return find_course_sector(course_grid_origin());
}
