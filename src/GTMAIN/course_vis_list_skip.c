#include "gtmain_internal.h"

void *course_skip_vis_list(unsigned short *list)
{
    return (char *)list + (((*list | 1) << 1) + 2);
}
