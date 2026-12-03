#include "vector_math.h"
#include "gt_render.h"
#include "psx_hw.h"
#include "gtmain_internal.h"

/* In: yaw, pitch, roll. Out: Q12 rotation. Uses: GTE rotation and vector registers. */

void rotation_from_yxz(short *out, int yaw, int pitch, int roll)
{
    short *py, *pp, *pr;
    int sy, cy, sin_p, cp, neg_sin_p, sr, cr;
    int m01, m21, m2, m8;
    int cp16, nsy, cr16, nsr;
    int x, y, z;

    py = &gt_sin_tbl[yaw & 0xfff];
    pp = &gt_sin_tbl[pitch & 0xfff];
    sin_p = pp[0];
    sy = py[0];
    neg_sin_p = -sin_p;
    MIPS_MULT(sy, neg_sin_p);
    cy = py[1024];
    cp = pp[1024];
    MIPS_MFLO(m01);
    m01 >>= 12;
    MIPS_MULT(cy, neg_sin_p);

    pr = &gt_sin_tbl[roll & 0xfff];
    sr = pr[0];
    cr = pr[1024];
    MIPS_MFLO(m21);
    m21 >>= 12;

    m01 &= 0xffff;
    MIPS_MULT(sy, cp);
    cp16 = cp << 16;
    nsy = -sy;
    cr16 = cr & 0xffff;
    __asm__ volatile ("ctc2 %0, $0" : : "r"(cy));
    __asm__ volatile ("ctc2 %0, $1" : : "r"(m01));
    __asm__ volatile ("ctc2 %0, $2" : : "r"(cp16));
    __asm__ volatile ("ctc2 %0, $3" : : "r"(nsy));
    __asm__ volatile ("ctc2 %0, $4" : : "r"(m21));
    __asm__ volatile (".set noreorder; mtc2 %0, $0; .set reorder" : : "r"(cr16));
    __asm__ volatile (".set noreorder; mtc2 %0, $1; .set reorder" : : "r"(sr));
    nsr = (-sr) & 0xffff;
    GTE_RTV0();

    __asm__ volatile (".set noreorder; mtc2 %0, $2; .set reorder" : : "r"(nsr));
    __asm__ volatile (".set noreorder; mtc2 %0, $3; .set reorder" : : "r"(cr));
    MIPS_MFLO(m2);
    out[2] = m2 >> 12;
    MIPS_MULT(cy, cp);
    GTE_MFC2(9, x);
    GTE_MFC2(10, y);
    GTE_MFC2(11, z);
    out[0] = x;
    out[3] = y;
    __asm__ volatile ("nop; nop; c2 0x48e012");
    out[6] = z;
    out[5] = sin_p;

    MIPS_MFLO(m8);
    out[8] = m8 >> 12;
    GTE_MFC2(9, x);
    GTE_MFC2(10, y);
    GTE_MFC2(11, z);
    out[1] = x;
    out[4] = y;
    out[7] = z;
}
