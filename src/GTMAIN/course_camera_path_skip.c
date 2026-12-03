#include "gtmain_internal.h"

void *course_skip_camera_path(unsigned short *path)
{
    switch (path[0]) {
    case 0:
        return (char *)path + ((path[1] << 4) + 4);
    case 1:
        return (char *)path + (path[1] * 56 + 4);
    default:
        return 0;
    }
}
