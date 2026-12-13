#include "camera_view.h"
#include "gtmenu_internal.h"

/* Loads a context's model matrix into the GTE with its Y row negated, and keeps the
 * negated matrix as the context's model matrix. */

void set_mv_matrix_neg_y(RenderCtx *ctx, short *m)
{
#include "set_mv_matrix_neg_y.inc"
}

/* Loads a render context's light matrix and light colour matrix into the GTE. */

void gte_load_clip_planes(RenderCtx *ctx)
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
