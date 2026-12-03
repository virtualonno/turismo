/* In: yaw, pitch, roll (4096 per turn). Out: 3x3 rotation, 4.12. Uses: gt_sin_tbl, GTE rotation and vector registers. */
#include "gt_render.h"
#include "psx_hw.h"

extern short gt_sin_tbl[];


void rotation_from_yxz(short *out, int yaw, int pitch, int roll)
{
    short *py, *pp, *pr;
    int sy, cy, sp, cp, nsp, sr, cr;
    int r01, m21, m2, m8;
    int cp16, nsy, cr16, nsr;
    int x, y, z;

    py = &gt_sin_tbl[yaw & 0xfff];
    pp = &gt_sin_tbl[pitch & 0xfff];
    sp = pp[0];
    sy = py[0];
    nsp = -sp;
    MIPS_MULT(sy, nsp);
    cy = py[1024];
    cp = pp[1024];
    MIPS_MFLO(r01);
    r01 >>= 12;
    MIPS_MULT(cy, nsp);

    pr = &gt_sin_tbl[roll & 0xfff];
    sr = pr[0];
    cr = pr[1024];
    MIPS_MFLO(m21);
    m21 >>= 12;

    r01 &= 0xffff;
    MIPS_MULT(sy, cp);
    cp16 = cp << 16;
    nsy = -sy;
    cr16 = cr & 0xffff;
    __asm__ volatile ("ctc2 %0, $0" : : "r"(cy));
    __asm__ volatile ("ctc2 %0, $1" : : "r"(r01));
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
    out[5] = sp;

    MIPS_MFLO(m8);
    out[8] = m8 >> 12;
    GTE_MFC2(9, x);
    GTE_MFC2(10, y);
    GTE_MFC2(11, z);
    out[1] = x;
    out[4] = y;
    out[7] = z;
}
