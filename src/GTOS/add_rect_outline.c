#include "gtos_internal.h"

#include "common_draw_rect_outline.inl"

void *add_rect_outline(void *ot, const void *rect, unsigned int color)
{
    return common_draw_rect_outline_body(&g_gtos_gpu_pkt_ptr, ot, rect, color);
}
