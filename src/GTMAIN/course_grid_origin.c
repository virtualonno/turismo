#include "course_data.h"
#include "gtmain_internal.h"
/* The starting grid's origin in the course data. */

int *course_grid_origin(void)
{
    return g_gtmain_course_data_ptr->grid_origin;
}

/* The starting grid's heading in the course data. */

int course_grid_angle(void)
{
    return g_gtmain_course_data_ptr->grid_angle;
}
