/* Adds the GPU drawing-area prims (0xE3 top-left, 0xE4 bottom-right) that clip to a rectangle. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "graphics/gt_render.h"
#include "../gtmenu_internal.h"
#include "graphics/graphics_decls.h"

typedef struct DrAreaPrim {
    unsigned char ot_link[3];
    unsigned char len;
    union {
        unsigned int raw;
        struct DrAreaBitfield {
            unsigned int x : 10;
            unsigned int y : 10;
            unsigned int hi : 12;
        } bf;
    } code;
} DrAreaPrim;

void add_draw_area_rect(unsigned int *ot, RECT *rect)
{
    DrAreaPrim *p1;
    DrAreaPrim *p2;

    p1 = g_gpu_pkt_ptr;
    {
        unsigned int link = (unsigned int)p1 << 8;
        unsigned int ot_next;
        g_gpu_pkt_ptr = p1 + 1;
        LWL_OFF(ot_next, ot, 2);
        SWL_OFF(link, ot, 2);
        SWL_OFF(ot_next, p1, 2);
    }
    p1->len = 1;
    p1->code.raw = 0xe3000000U;
    p1->code.bf.x = rect->x;
    p1->code.bf.y = rect->y;

    p2 = g_gpu_pkt_ptr;
    {
        unsigned int link = (unsigned int)p2 << 8;
        unsigned int ot_next;
        g_gpu_pkt_ptr = p2 + 1;
        LWL_OFF(ot_next, ot, 2);
        SWL_OFF(link, ot, 2);
        SWL_OFF(ot_next, p2, 2);
    }
    p2->len = 1;
    p2->code.raw = 0xe4000000U;
    p2->code.bf.x = rect->x + rect->w - 1;
    p2->code.bf.y = rect->y + rect->h - 1;
}
