#include "gt_render.h"

extern void *g_gpu_pkt_ptr;

void *draw_line_f2(unsigned int *ot, unsigned int *coords, unsigned int color)
{
#include "draw_line_f2.inc"
}
