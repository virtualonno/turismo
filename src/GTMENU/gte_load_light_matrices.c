/* Loads a render context's light matrix and light colour matrix into the GTE. */
#include "camera_view.h"

void gte_load_light_matrices(RenderCtx *ctx)
{
    volatile unsigned int *p = (volatile unsigned int *)ctx;
    unsigned int w0, w1;

    w0 = p[29];
    w1 = p[30];
    __asm__ volatile ("ctc2 %0, $8" : : "r"(w0));
    w0 = p[31];
    __asm__ volatile ("ctc2 %0, $9" : : "r"(w1));
    w1 = p[32];
    __asm__ volatile ("ctc2 %0, $10" : : "r"(w0));
    w0 = p[33];
    __asm__ volatile ("ctc2 %0, $11" : : "r"(w1));
    __asm__ volatile ("ctc2 %0, $12" : : "r"(w0));

    w0 = p[34];
    w1 = p[35];
    __asm__ volatile ("ctc2 %0, $16" : : "r"(w0));
    w0 = p[36];
    __asm__ volatile ("ctc2 %0, $17" : : "r"(w1));
    w1 = p[37];
    __asm__ volatile ("ctc2 %0, $18" : : "r"(w0));
    w0 = p[38];
    __asm__ volatile ("ctc2 %0, $19" : : "r"(w1));
    __asm__ volatile ("ctc2 %0, $20" : : "r"(w0));
}

asm("\t.globl\tgte_load_clip_planes\ngte_load_clip_planes = gte_load_light_matrices\n");
