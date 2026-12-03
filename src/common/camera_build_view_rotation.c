/* A camera's angles (+0x84) are read back from its rotation (+0x8c); its view matrix (+0xa0)
 * is that rotation transposed, times the basis when one is given. */
#include <sys/types.h>
#include <libgte.h>

void matrix_to_rot(SVECTOR *rot, MATRIX *mat);
void matrix_transpose(short *dst, short *src);
void matrix_mul(short *dst, int *lhs, int *rhs);

void camera_build_view_rotation(void *camera, void *basis)
{
    char *cam = camera;

    matrix_to_rot((SVECTOR *)(cam + 0x84), (MATRIX *)(cam + 0x8c));
    matrix_transpose((short *)(cam + 0xa0), (short *)(cam + 0x8c));
    if (basis != 0) {
        matrix_mul((short *)(cam + 0xa0), (int *)basis, (int *)(cam + 0xa0));
    }
}
