#include <inline_c.h>
#include "camera_view.h"

void camera_build_horiz_planes(CameraView *);
void camera_build_vert_planes(CameraView *);

void camera_set_frustum(CameraView *view)
{
    int scale;
    int lz;

    view->w = view->x1 - view->x0;
    view->h = view->y1 - view->y0;
    camera_build_horiz_planes(view);
    camera_build_vert_planes(view);
    scale = (view->dist << 13) / view->w;
    view->far_z = 32767;
    view->near_z = (view->dist >> 1) + 1;
    view->scale = scale;
    view->scale_sq = (int)(((long long)scale * (long long)scale) >> 12);
    /* GTE LZCS in, LZCR out: the count of leading zeros */
    gte_ldlzc(scale);
    gte_nop();
    gte_nop();
    __asm__ volatile ("mfc2 %0, $31" : "=r"(lz));
    view->scale_log2 = 31 - lz;
}
