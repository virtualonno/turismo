#include "gt_config.h"
#include <sys/types.h>
#include <libgte.h>
#include <inline_c.h>
#include "race_camera.h"
#include "gte_inline.h"

/* Race camera: triangle and cross step the followed car one place up or down the order. */


#if GT_LOCALE_US
#define g_gtmain_active_event_kind g_gtmain_us_active_event_kind
#elif GT_LOCALE_EU
#define g_gtmain_active_event_kind g_gtmain_eu_active_event_kind
#endif

extern unsigned char g_gtmain_active_event_kind;
CarSlot *find_car_by_rank(int rank);

void camera_cycle_car(RaceCamera *cam, int buttons)
{
    int pad = buttons;
    int step;
    CarSlot *car;

    if (g_gtmain_active_event_kind != 2) {
        step = 0;
        if (pad & 0x10)
            step = pad | ~pad;
        if (pad & 0x40)
            ++step;
        if (step) {
            car = find_car_by_rank(cam->car->phys.rank + step);
            if (car)
                cam->car = car;
        }
    }
}

#define GTE_LOAD_IR123(x, y, z) __asm__ volatile ( \
    ".set noreorder\n\t" \
    "mtc2 %0, $9\n\t" \
    "mtc2 %1, $10\n\t" \
    "mtc2 %2, $11\n\t" \
    ".set reorder" \
    : : "r"(x), "r"(y), "r"(z))

static inline void gte_load_dir_xz(int ir1, int ir2)
{
    __asm__ volatile (
        ".set noreorder\n\t"
        "mtc2 %0, $9\n\t"
        "mtc2 %1, $10\n\t"
        ".set reorder"
        : : "r"(ir1), "r"(ir2));
}

int fixed_sqrt(unsigned int value, int fraction);

void rotation_from_direction(MATRIX *out, long *dir)
{
    int x, y, z;
    int ax, ay, az;
    int leading, horiz_leading, shift;
    int sx, sy, sz;
    int xx, yy, zz, x2, z2;
    int len, horizontal, zs;
    int sinPitch, cosPitch, sinYaw, cosYaw;
    int xy, xz, zy, zz2;

    x = dir[0];
    y = dir[1];
    z = dir[2];
    ax = x;
    if (x < 0) ax = -x;
    ay = y;
    if (y < 0) ay = -y;
    az = z;
    if (z < 0) az = -z;
    gte_ldlzc(ax | ay | az);
    gte_nop();
    gte_nop();
    __asm__ volatile ("mfc2 %0, $31" : "=r"(leading));
    shift = 17 - leading;
    if (shift >= 0) {
        sx = x >> shift;
        sy = y >> shift;
        sz = z >> shift;
    } else {
        shift = -shift;
        sx = x << shift;
        sy = y << shift;
        sz = z << shift;
    }
    GTE_LOAD_IR123(sx, sy, sz);
    gte_nop();
    gte_nop();
    GTE_SQR0_B();
    __asm__ volatile ("mfc2 %0, $25" : "=r"(xx));
    __asm__ volatile ("mfc2 %0, $26" : "=r"(yy));
    __asm__ volatile ("mfc2 %0, $27" : "=r"(zz));
    sinPitch = 0;
    cosPitch = 4096;
    len = fixed_sqrt(xx + yy + zz, 0);
    if (len != 0) {
        horizontal = fixed_sqrt(xx + zz, 0);
        sinPitch = (sy << 12) / len;
        cosPitch = (horizontal << 12) / len;
    }

    gte_ldlzc(ax | az);
    gte_nop();
    gte_nop();
    __asm__ volatile ("mfc2 %0, $31" : "=r"(horiz_leading));
    shift = 17 - horiz_leading;
    if (shift >= 0) {
        zs = z >> shift;
        x >>= shift;
    } else {
        shift = -shift;
        x <<= shift;
        zs = z << shift;
    }
    gte_load_dir_xz(x, zs);
    gte_nop();
    gte_nop();
    GTE_SQR0_B();
    __asm__ volatile ("mfc2 %0, $25" : "=r"(x2));
    __asm__ volatile ("mfc2 %0, $26" : "=r"(z2));
    sinYaw = 0;
    cosYaw = 4096;
    horizontal = fixed_sqrt(x2 + z2, 0);
    if (horizontal != 0) {
        sinYaw = (x << 12) / horizontal;
        cosYaw = (zs << 12) / horizontal;
    }

    xy = sinYaw * sinPitch;
    xz = sinYaw * cosPitch;
    zy = cosYaw * sinPitch;
    zz2 = cosYaw * cosPitch;
    out->m[0][0] = cosYaw;
    out->m[1][0] = 0;
    out->m[1][1] = cosPitch;
    out->m[1][2] = sinPitch;
    out->m[2][0] = -sinYaw;
    out->m[0][1] = -(xy >> 12);
    out->m[0][2] = xz >> 12;
    out->m[2][1] = -(zy >> 12);
    out->m[2][2] = zz2 >> 12;
}
