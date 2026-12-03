#include "gtmain_internal.h"

void *course_data_skip_entries(int *list, char *unused)
{
    return (char *)list + ((*list << 4) + 4);
}
