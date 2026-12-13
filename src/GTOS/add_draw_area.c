#include "gt_render.h"
#include "psx_hw.h"
#include "gtos_internal.h"

void *add_draw_area(unsigned int *ot, unsigned int offset, unsigned int top_left, unsigned int bottom_right)
{
    unsigned int *p = g_gpu_pkt_ptr;
    unsigned int link;
    unsigned int ot_next;

    p[0] = 0x03000000;
    link = (unsigned int)p << 8;
    p[1] = top_left | 0xe3000000;
    p[2] = bottom_right | 0xe4000000;
    p[3] = offset | 0xe5000000;
    LWL_OFF(ot_next, ot, 2);
    SWL_OFF(link, ot, 2);
    SWL_OFF(ot_next, p, 2);
    g_gpu_pkt_ptr = p + 4;
    return p;
}

/* Draw-mode packet (GP0 0xE1) linked into an ordering table entry: the font's
   texture page, keeping GPUSTAT bits 9-10 (dither, draw to display area). */

void *add_tpage(unsigned short *font, void *ot)
{
    unsigned int gpu_stat = *(volatile unsigned int *)GPU_STATUS_ADDR;
    unsigned int cmd = (font[5] | (gpu_stat & 0x600)) | 0xe1000000;
    unsigned int *p = g_gpu_pkt_ptr;
    p[0] = 0x01000000;
    p[1] = cmd;
    __asm__ volatile(
        "lwl %0, 2(%1)\n\t"
        "swl %2, 2(%1)\n\t"
        "swl %0, 2(%3)"
        : "=&r"(cmd) : "r"(ot), "r"((unsigned int)p << 8), "r"(p) : "memory");
    g_gpu_pkt_ptr = p + 2;
    return p;
}
