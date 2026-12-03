#include "gtmain_internal.h"

#define GTE_LOAD_IR0123(ir0, ir1, ir2, ir3) __asm__ volatile ( \
    ".set noreorder\n\t" \
    "mtc2 %0, $8\n\t" \
    "mtc2 %1, $9\n\t" \
    "mtc2 %2, $10\n\t" \
    "mtc2 %3, $11\n\t" \
    ".set reorder" \
    : : "r"(ir0), "r"(ir1), "r"(ir2), "r"(ir3))

#define GTE_GPF0() __asm__ volatile ("nop; nop; c2 0x190003d")
#define GTE_GPL0() __asm__ volatile ("nop; nop; c2 0x1a0003e")

#define GTE_READ_MAC123(m1, m2, m3) __asm__ volatile ( \
    "mfc2 %0, $25\n\t" \
    "mfc2 %1, $26\n\t" \
    "mfc2 %2, $27" \
    : "=r"(m1), "=r"(m2), "=r"(m3))

int blend_color16(unsigned short c0, unsigned short c1, short t)
{
    int w;
    int r0, g0, b0, stp0;
    int r1, g1, b1, stp1;
    unsigned int r, g, b;
    int s;

    w = 4096 - t;
    r0 = c0 & 0x1f;
    g0 = (c0 >> 5) & 0x1f;
    b0 = (c0 >> 10) & 0x1f;
    stp0 = c0 >> 15;
    GTE_LOAD_IR0123(w, r0, g0, b0);
    GTE_GPF0();
    w = t;
    r1 = c1 & 0x1f;
    g1 = (c1 >> 5) & 0x1f;
    b1 = (c1 >> 10) & 0x1f;
    stp1 = c1 >> 15;
    GTE_LOAD_IR0123(w, r1, g1, b1);
    GTE_GPL0();
    s = stp0;
    if (t >= 2048) s = stp1;
    GTE_READ_MAC123(r, g, b);
    r >>= 12;
    g >>= 12;
    b >>= 12;
    return (r | (g << 5) | (b << 10) | (s << 15)) & 0xffff;
}
