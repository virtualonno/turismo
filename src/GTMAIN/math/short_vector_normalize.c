#include "../vector_math.h"
#include "math/math_decls.h"


int short_vector_normalize(SVECTOR *out, SVECTOR *in)
{
    int len = 0;
    int x = in->vx, y = in->vy, z = in->vz;
    if (x | y | z) {
        int sum = x * x;
        sum += y * y;
        sum += z * z;
        len = fixed_sqrt(sum, 0);
        x = (x << 12) / len;
        y = (y << 12) / len;
        z = (z << 12) / len;
    }
    out->vx = x;
    out->vy = y;
    out->vz = z;
    return len;
}
