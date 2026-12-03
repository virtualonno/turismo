/* Scales a 3x3 rotation matrix on the GTE: dst = src * scale, 4.12; dst may be src. */
#include "gt_render.h"
#include "gtmenu_internal.h"

void gtmenu_matrix_scale(short *dst, int *src, int scale)
{
    unsigned int s;
    int r0, r1, r2;

    s = scale & 0xffff;
    {
        volatile unsigned int *m = (volatile unsigned int *)src;
        unsigned int m0, m1;

        m0 = m[0];
        m1 = m[1];
        __asm__ volatile ("ctc2 %0, $0" : : "r"(m0));
        m0 = m[2];
        __asm__ volatile ("ctc2 %0, $1" : : "r"(m1));
        m1 = m[3];
        __asm__ volatile ("ctc2 %0, $2" : : "r"(m0));
        m0 = m[4];
        __asm__ volatile ("ctc2 %0, $3" : : "r"(m1));
        __asm__ volatile (".set noreorder\n\tctc2 %0, $4\n\t.set reorder" : : "r"(m0));
    }

    __asm__ volatile ("mtc2 %0, $0" : : "r"(s));
    __asm__ volatile ("mtc2 %0, $1" : : "r"(0));
    GTE_RTV0();

    __asm__ volatile (".set noreorder; mtc2 %0, $4; mtc2 %1, $5; .set reorder"
                      : : "r"(0), "r"(s));
    __asm__ volatile (".set noreorder; mtc2 %0, $2; mtc2 %1, $3; .set reorder"
                      : : "r"(s << 16), "r"(0));

    GTE_MFC2(9, r0);
    GTE_MFC2(10, r1);
    GTE_MFC2(11, r2);
    __asm__ volatile ("nop; nop; c2 0x48e012");
    dst[0] = r0;
    dst[3] = r1;
    dst[6] = r2;

    GTE_MFC2(9, r0);
    GTE_MFC2(10, r1);
    GTE_MFC2(11, r2);
    __asm__ volatile ("nop; nop; c2 0x496012");
    dst[1] = r0;
    dst[4] = r1;
    dst[7] = r2;

    GTE_MFC2(9, r0);
    GTE_MFC2(10, r1);
    GTE_MFC2(11, r2);
    dst[2] = r0;
    dst[5] = r1;
    dst[8] = r2;
}

asm("\t.globl\tmatrix_scale\nmatrix_scale = gtmenu_matrix_scale\n");
