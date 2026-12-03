#include "vector_math.h"
#include "gt_render.h"

/* In: rotation and word vector. Out: rotated word vector. Uses: GTE rotation and vector registers. */
void rotate_vector_long(int *out, const short *rotation, const int *in)
{
    int x, y, z;
    int lx, ly, lz, xy;
    int rx, ry, rz;
    int mz;

    {
        const volatile unsigned int *m = (const volatile unsigned int *)rotation;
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
        __asm__ volatile ("ctc2 %0, $4" : : "r"(m0));
    }
    x = in[0];
    y = in[1];
    z = in[2];
    lx = x & 0xfff;
    ly = y & 0xfff;
    lz = z & 0xfff;
    xy = lx | (ly << 16);
    __asm__ volatile (".set noreorder; mtc2 %0, $0; mtc2 %1, $1; .set reorder"
                      : : "r"(xy), "r"(lz));
    x >>= 12;
    y >>= 12;
    GTE_RTV0();

    z >>= 12;
    lx = x & 0xfff;
    ly = y & 0xfff;
    lz = z & 0xfff;
    xy = lx | (ly << 16);
    GTE_MFC2(9, rx);
    GTE_MFC2(10, ry);
    GTE_MFC2(11, rz);
    __asm__ volatile (".set noreorder; mtc2 %0, $0; mtc2 %1, $1; .set reorder"
                      : : "r"(xy), "r"(lz));
    lx = x >> 12;
    ly = y >> 12;
    GTE_RTV0_SF0();

    lz = z >> 12;
    xy = lx & 0xffff;
    xy |= ly << 16;
    GTE_MFC2(25, lx);
    GTE_MFC2(26, ly);
    GTE_MFC2(27, mz);
    __asm__ volatile (".set noreorder; mtc2 %0, $0; mtc2 %1, $1; .set reorder"
                      : : "r"(xy), "r"(lz));
    rx += lx;
    ry += ly;
    GTE_RTV0_SF0();

    rz += mz;
    GTE_MFC2(25, lx);
    GTE_MFC2(26, ly);
    GTE_MFC2(27, mz);
    lx <<= 12;
    ly <<= 12;
    mz <<= 12;
    rx += lx;
    ry += ly;
    rz += mz;
    out[0] = rx;
    out[1] = ry;
    out[2] = rz;
}
