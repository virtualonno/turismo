#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

int rect_contains_point(RECT r, short px, short py)
{
    if (px >= r.x && px < r.x + r.w && py >= r.y && py < r.y + r.h) {
        return 1;
    }
    return 0;
}
