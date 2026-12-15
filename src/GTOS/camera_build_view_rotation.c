#include <sys/types.h>
#include <libgte.h>
#include "camera_view.h"
#include "gtos_internal.h"

char identity_matrix[20] __attribute__((aligned(4))) = {
    0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x10, 0x00, 0x00,
};

/* A camera's angles (+0x84) are read back from its rotation (+0x8c); its view matrix (+0xa0)
 * is that rotation transposed, times the basis when one is given. */
void matrix_to_rot(SVECTOR *rot, MATRIX *mat);

void camera_build_view_rotation(void *camera, void *basis)
{
    CameraPose *cam = (CameraPose *)camera;

    matrix_to_rot(&cam->angles, (MATRIX *)&cam->rot_mat);
    matrix_transpose((short *)&cam->view_mat, (short *)&cam->rot_mat);
    if (basis != 0) {
        matrix_mul((char *)&cam->view_mat, basis, (char *)&cam->view_mat);
    }
}
