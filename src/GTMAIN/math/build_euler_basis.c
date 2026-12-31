#include "../gtmain_internal.h"

void build_euler_basis(short *right, short *fwd, short *up, int pitch, int roll, int yaw)
{
    int sin_p = gt_sin_tbl[pitch & 0xfff];
    int cos_p = gt_cos_tbl[pitch & 0xfff];
    int sr = gt_sin_tbl[roll & 0xfff];
    int cr = gt_cos_tbl[roll & 0xfff];
    int sy = gt_sin_tbl[yaw & 0xfff];
    int cy = gt_cos_tbl[yaw & 0xfff];
    int cy_sr = (cy * sr) / 4096;
    int sy_sr = (sy * sr) / 4096;
    fwd[0] = (cy * cr) / 4096;
    fwd[1] = (sy * cr) / 4096;
    fwd[2] = -sr;
    right[0] = (cy_sr * sin_p) / 4096 - (sy * cos_p) / 4096;
    right[1] = (sy_sr * sin_p) / 4096 + (cy * cos_p) / 4096;
    right[2] = (cr * sin_p) / 4096;
    up[0] = (cy_sr * cos_p) / 4096 + (sy * sin_p) / 4096;
    up[1] = (sy_sr * cos_p) / 4096 - (cy * sin_p) / 4096;
    up[2] = (cr * cos_p) / 4096;
}
