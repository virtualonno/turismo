#include "graphics/gt_render.h"
#include "../gtmenu_internal.h"
#include "graphics/graphics_decls.h"
#include "graphics/draw_rect_poly.inc"

unsigned int *draw_filled_rect(unsigned int *ot, const void *rect, unsigned int color)
{
    return draw_rect_poly_emit(ot, rect, color);
}
