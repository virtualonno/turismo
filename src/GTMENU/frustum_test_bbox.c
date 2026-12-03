/* View-frustum outcode test for an array of 3D points using the GTE clip planes. */
#include "gt_render.h"
#include "camera_view.h"

#define GTE_MTC2(reg, val) \
    __asm__ volatile (".set noreorder; mtc2 %0, $" #reg "; .set reorder" : : "r"(val))
#define GTE_CFC2(reg, dst) __asm__ volatile ("cfc2 %0, $" #reg : "=r"(dst))



unsigned int frustum_test_bbox_3d(FrustumView *view, FrustumPoint *pts, int count)
{
    unsigned int and_mask;
    unsigned int or_mask;
    unsigned int screen_and;
    unsigned int near_z;
    int screen_w;
    int screen_h;

    GTE_LOAD_V0(pts);
    /* kept: raise loop-depth weighting on or_mask/and_mask so they beat screen_and in global-alloc */
    do {
        or_mask = 0;
        and_mask = ~0u;
    } while (0);
    GTE_RTPS();
    screen_and = ~0u;
    near_z = view->near_z;
    screen_w = view->w;
    screen_h = view->h;

    while (count != 0) {
        int next_xy, next_z;
        int flag;
        int vx, vy, vz;
        int sxy;
        int d0, d1;
        unsigned int code;
        unsigned int scode;
        int sx, sy;

        next_xy = pts[1].xy;
        next_z = pts[1].z;
        GTE_CFC2(31, flag);
        GTE_MFC2(9, vx);
        GTE_MFC2(10, vy);
        GTE_MFC2(11, vz);
        GTE_MFC2(14, sxy);
        count--;
        pts++;
        GTE_LLIR();

        GTE_MTC2(2, (vx & 0xffff) | (vy << 16));
        GTE_MTC2(3, vz);
        GTE_MTC2(0, next_xy);
        GTE_MTC2(1, next_z);

        GTE_MFC2(9, d0);
        GTE_MFC2(10, d1);
        code = (unsigned int)(vz - near_z) >> 31;
        GTE_LCV1();
        d0 >>= 31;
        d0 &= 2;
        code |= d0;
        d1 >>= 31;
        d1 &= 4;
        code |= d1;
        if (flag < 0)
            code |= 0x20;

        GTE_MFC2(9, d0);
        GTE_MFC2(10, d1);
        d0 >>= 31;
        d0 &= 8;
        code |= d0;
        GTE_RTPS();
        d1 >>= 31;
        d1 &= 0x10;
        code |= d1;

        sx = (short)sxy;
        scode = 0;
        sy = sxy >> 16;
        if (sx < 0)
            scode |= 2;
        if (sx >= screen_w)
            scode |= 4;
        if (sy < 0)
            scode |= 8;
        if (sy >= screen_h)
            scode |= 0x10;
        if (flag < 0)
            scode = 0;

        or_mask |= code;
        and_mask &= code;
        screen_and &= scode;
    }

    return (and_mask | screen_and) | (or_mask << 16);
}

asm("\t.globl\tfrustum_test_points\nfrustum_test_points = frustum_test_bbox_3d\n");
