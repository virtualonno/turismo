#include "gtmain_internal.h"

struct CourseSurfaceQuery {
    int f0;
    unsigned short f4;
    short pad;
    int x;
    int z;
    int y;
    int out;
};

int probe_course_surface(int x, int z, int y, unsigned int *sector)
{
    struct CourseSurfaceQuery st;
    int v;
    st.f4 = *(unsigned short *)sector;
    st.x = x << 4;
    st.z = y << 4;
    st.y = z << 4;
    query_course_surface(&st);
    *sector = st.f4;
    v = st.out;
    if (v != 0x7fffffff) {
        v >>= 4;
    }
    return v;
}
