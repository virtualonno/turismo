#include "gtmain_internal.h"

void *course_skip_wall_edges(int *edges)
{
    return (char *)edges + ((*edges << 3) + 4);
}
