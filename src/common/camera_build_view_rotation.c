/* A camera's angles (+0x84) are read back from its rotation (+0x8c); its view matrix (+0xa0)
 * is that rotation transposed, times the basis when one is given. */
#include <sys/types.h>
#include <libgte.h>
#include "camera_view.h"

void matrix_to_rot(SVECTOR *rot, MATRIX *mat);
void matrix_transpose(short *dst, short *src);
void matrix_mul(short *dst, int *lhs, int *rhs);

void camera_build_view_rotation(void *camera, void *basis)
{
    CameraPose *cam = camera;

    matrix_to_rot((SVECTOR *)cam->angles, (MATRIX *)&cam->rot_mat);
    matrix_transpose((short *)&cam->view_mat, (short *)&cam->rot_mat);
    if (basis != 0) {
        matrix_mul((short *)&cam->view_mat, (int *)basis, cam->view_mat.word);
    }
}
