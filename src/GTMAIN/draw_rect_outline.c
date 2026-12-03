#include "gtmain_internal.h"

#include "common_draw_rect_outline.inl"

void *draw_rect_outline(void *ot, const void *rect, unsigned int color)
{
    return common_draw_rect_outline_body(&g_gtmain_prim_alloc_ptr, ot, rect, color);
}
asm("\t.globl\tadd_rect_outline\nadd_rect_outline = draw_rect_outline\n");
