#include "graphics/gt_render.h"
#include "../gtmain_internal.h"
#include "graphics/draw_rect_poly.inc"

unsigned int *draw_rect_poly(unsigned int *ot, const void *rect, unsigned int color)
{
    return draw_rect_poly_emit(ot, rect, color);
}
