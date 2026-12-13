#include "angle_delta.h"
#include "car_physics.h"
#include "gt_phys_math.h"
#include "wheel_contact.h"
#include "gtmain_internal.h"

int wrap_angle(int a)
{
    if (a < -2048) {
        do {
            a += 4096;
        } while (a < -2048);
    } else {
        while (a >= 2048) {
            a -= 4096;
        }
    }
    return a;
}

/* Signed angular difference. */

int angle_delta(int angle, int reference)
{
    int delta = wrap_angle(angle) - wrap_angle(reference);

    if (delta >= 2048) {
        delta -= 4096;
    } else if (delta < -2048) {
        delta += 4096;
    }
    return delta;
}

extern int g_gtmain_oval_frame_origin[3];
extern unsigned short g_gtmain_oval_frame_axis_x[4];
extern unsigned short g_gtmain_oval_frame_axis_y[4];

void oval_track_frame_set(int *origin, unsigned short *axis_x, unsigned short *axis_y)
{
    int i;
    for (i = 0; i < 3; i++) {
        g_gtmain_oval_frame_origin[i] = origin[i];
        g_gtmain_oval_frame_axis_x[i] = axis_x[i];
        g_gtmain_oval_frame_axis_y[i] = axis_y[i];
    }
}

int oval_track_distance(int *pos)
{
    int diff[3];
    int i;
    int x, y, r;
    long long tx, ty;

    for (i = 0; i < 3; i++)
        diff[i] = pos[i] - g_gtmain_oval_frame_origin[i];
    y = 0;
    x = 0;
    for (i = 0; i < 3; i++) {
        tx = (long long)(short)g_gtmain_oval_frame_axis_x[i] * diff[i];
        if (tx < 0)
            tx += 4095;
        x += tx >> 12;
        ty = (long long)(short)g_gtmain_oval_frame_axis_y[i] * diff[i];
        if (ty < 0)
            ty += 4095;
        y += ty >> 12;
    }
    if (x > 0x9fff)
        r = atan2_long(x - 0xa000, y) * 84 + 0xa000;
    else if (x <= -0xa000)
        r = (atan2_long(-(x + 0xa000), -y) + 2048) * 84 + 0x1e000;
    else if (y > 0) {
        r = x;
        if (r < 0)
            r += 0x7c000;
    } else
        r = 0x3e000 - x;
    return r << 4;
}

/* Four wheel offsets projected onto the car axes. */

void update_wheel_offsets(CarPhys *car)
{
    CarCfg *cfg = &car->cfg;
    /* declaration order preserves o1_sched_no_rerun_hf register allocation */
    CarCfg *planar;
    int front_z_prod, rear_z_prod, front_side_z_prod, rear_side_z_prod;
    int front_x_prod, front_y_prod, rear_x_prod, rear_y_prod;
    int front_side_x_prod, front_side_y_prod, rear_side_x_prod, rear_side_y_prod;
    int front_z, rear_z, front_side_z, rear_side_z;
    int front_x, front_y, rear_x, rear_y;
    int front_side_x, front_side_y, rear_side_x, rear_side_y;

    front_z_prod = car->axis_x[2] * cfg->front_axle_arm;
    if (front_z_prod < 0) front_z_prod += 4095;

    rear_z_prod = car->axis_x[2] * cfg->rear_axle_arm;
    front_z = front_z_prod >> 12;
    if (rear_z_prod < 0) rear_z_prod += 4095;

    front_side_z_prod = car->axis_y[2] * cfg->front_half_track;
    rear_z = rear_z_prod >> 12;
    if (front_side_z_prod < 0) front_side_z_prod += 4095;

    rear_side_z_prod = car->axis_y[2] * cfg->rear_half_track;
    front_side_z = front_side_z_prod >> 12;
    if (rear_side_z_prod < 0) rear_side_z_prod += 4095;

    front_x_prod = car->axis_x[0] * car->cfg.front_axle_arm;
    rear_side_z = rear_side_z_prod >> 12;
    planar = &car->cfg;

    car->w[0].offset_z = front_z - front_side_z;
    car->w[1].offset_z = front_side_z + front_z;
    car->w[2].offset_z = -rear_side_z - rear_z;
    car->w[3].offset_z = rear_side_z - rear_z;

    if (front_x_prod < 0) front_x_prod += 4095;

    front_y_prod = car->axis_x[1] * planar->front_axle_arm;
    front_x = front_x_prod >> 12;
    if (front_y_prod < 0) front_y_prod += 4095;

    rear_x_prod = car->axis_x[0] * planar->rear_axle_arm;
    front_y = front_y_prod >> 12;
    if (rear_x_prod < 0) rear_x_prod += 4095;

    rear_y_prod = car->axis_x[1] * planar->rear_axle_arm;
    rear_x = rear_x_prod >> 12;
    if (rear_y_prod < 0) rear_y_prod += 4095;

    front_side_x_prod = car->axis_y[0] * planar->front_half_track;
    rear_y = rear_y_prod >> 12;
    if (front_side_x_prod < 0) front_side_x_prod += 4095;

    front_side_y_prod = car->axis_y[1] * planar->front_half_track;
    front_side_x = front_side_x_prod >> 12;
    if (front_side_y_prod < 0) front_side_y_prod += 4095;

    rear_side_x_prod = car->axis_y[0] * planar->rear_half_track;
    front_side_y = front_side_y_prod >> 12;
    if (rear_side_x_prod < 0) rear_side_x_prod += 4095;

    rear_side_y_prod = car->axis_y[1] * planar->rear_half_track;
    rear_side_x = rear_side_x_prod >> 12;
    if (rear_side_y_prod < 0) rear_side_y_prod += 4095;
    rear_side_y = rear_side_y_prod >> 12;

    car->w[0].offset_x = front_x - front_side_x;
    car->w[0].offset_y = front_y - front_side_y;
    car->w[1].offset_x = front_side_x + front_x;
    car->w[1].offset_y = front_side_y + front_y;
    car->w[2].offset_x = -rear_side_x - rear_x;
    car->w[2].offset_y = -rear_side_y - rear_y;
    car->w[3].offset_x = rear_side_x - rear_x;
    car->w[3].offset_y = rear_side_y - rear_y;
}

typedef struct {
    char lead_padding[8];
    short id;
    short after_id_padding;
    int x, z, y;
} WheelRay;

void build_wheel_surface_queries(CarSlot *cars, int count)
{
    int i, j;

    for (i = 0; i < count; i++) {
        CarPhys *car = &cars[i].phys;
        CarCfg *cfg = &car->cfg;
        int ax, ay, bx, by, cx, cy, dx, dy;

        { int t = car->axis_x[0]; t *= cfg->front_axle_arm; if (t < 0) t += 4095; ax = t >> 12; }
        { int t = car->axis_x[1]; t *= cfg->front_axle_arm; if (t < 0) t += 4095; ay = t >> 12; }
        { int t = car->axis_x[0]; t *= cfg->rear_axle_arm; if (t < 0) t += 4095; bx = t >> 12; }
        { int t = car->axis_x[1]; t *= cfg->rear_axle_arm; if (t < 0) t += 4095; by = t >> 12; }
        { int t = car->axis_y[0]; t *= cfg->front_half_track; if (t < 0) t += 4095; cx = t >> 12; }
        { int t = car->axis_y[1]; t *= cfg->front_half_track; if (t < 0) t += 4095; cy = t >> 12; }
        { int t = car->axis_y[0]; t *= cfg->rear_half_track; if (t < 0) t += 4095; dx = t >> 12; }
        { int t = car->axis_y[1]; t *= cfg->rear_half_track; if (t < 0) t += 4095; dy = t >> 12; }

        car->w[0].offset_x = ax - cx;
        car->w[0].offset_y = ay - cy;
        car->w[1].offset_x = cx + ax;
        car->w[1].offset_y = cy + ay;
        car->w[2].offset_x = -dx - bx;
        car->w[2].offset_y = -dy - by;
        car->w[3].offset_x = dx - bx;
        car->w[3].offset_y = dy - by;
    }

    for (i = 0; i < count; i++) {
        CarPhys *car = &cars[i].phys;
        for (j = 0; j < 4; j++) {
            WheelPhys *wheel = &car->w[j];
            int x, y, a, b, m, d;
            long long scaled;

            switch (j) {
            case 0:
                x = car->fwd_speed;
                y = car->axle_side_speed[0];
                break;
            case 1:
                x = car->fwd_speed;
                y = car->axle_side_speed[0];
                break;
            case 2:
                x = car->fwd_speed;
                y = car->axle_side_speed[1];
                break;
            case 3:
                x = car->fwd_speed;
                y = car->axle_side_speed[1];
                break;
            default:
                x = 0;
                y = 0;
                break;
            }
            a = x;
            b = y;
            if (a < 0)
                a = -a;
            if (b < 0)
                b = -b;
            m = a;
            if (b < a)
                m = b;
            d = a + b - (m >> 1);
            scaled = (long long)d * 82;
            if (scaled < 0)
                scaled += 4095;
            d = scaled >> 12;
            if (d > 4096)
                d = 4096;
            wheel->ripple_amp = d;
            ((WheelRay *)PSX_SCRATCHPAD_ADDR + j + i * 4)->x = (wheel->offset_x + car->pos[0]) << 4;
            ((WheelRay *)PSX_SCRATCHPAD_ADDR + j + i * 4)->z = (wheel->offset_z + car->pos[2]) << 4;
            ((WheelRay *)PSX_SCRATCHPAD_ADDR + j + i * 4)->y = (wheel->offset_y + car->pos[1]) << 4;
            ((WheelRay *)PSX_SCRATCHPAD_ADDR + j + i * 4)->id = car->course_sector;
        }
    }
}

/* Course surface queries for the wheel positions in scratchpad RAM. */

struct SurfaceQuery;

void probe_wheel_surfaces(CarSlot *cars, int count)
{
    int i, j;
    for (i = 0; i < count; i++) {
        for (j = 0; j < 4; j++) {
            query_course_surface((struct SurfaceQuery *)(WHEEL_QUERY_SCRATCHPAD + i * 96 + j * 24));
        }
    }
}

/* Wheel contact state derived from course surface queries. */

extern short surface_ripple_scale[8];

typedef struct {
    unsigned char surface;
    unsigned char detail;
    unsigned char flags;
    unsigned char after_flags_padding;
    unsigned short sector;
    short after_sector_padding;
    int query_x;
    int query_y;
    int query_z;
    int height;
} ContactSample;

#define WHEEL_QUERY(i, j) ((ContactSample *)WHEEL_QUERY_SCRATCHPAD + (j) + (i) * 4)

void update_wheel_contacts(CarSlot *cars, int count)
{
    int i, j;

    for (i = 0; i < count; i++) {
        CarPhys *car = &cars[i].phys;
        int hits = 0;

        car->course_sector = WHEEL_QUERY(i, 0)->sector;
        for (j = 0; j < 4; j++) {
            WheelPhys *wheel = &car->w[j];
            int height = WHEEL_QUERY(i, j)->height;

            if (height != 0x7fffffff) {
                wheel->ground_height = FMUL(wheel->ground_height, 1024) + FMUL(height >> 4, 3072);
                wheel->surface = WHEEL_QUERY(i, j)->surface;
                wheel->surface_detail = WHEEL_QUERY(i, j)->detail;
                if (WHEEL_QUERY(i, j)->flags & 2)
                    hits++;
                if (surface_ripple_scale[wheel->surface] != 0) {
                    int s = gt_sin_tbl[(WHEEL_QUERY(i, j)->query_x & 0x1ff0) / 2];
                    int c = gt_cos_tbl[(WHEEL_QUERY(i, j)->query_z & 0x1ff0) / 2];
                    int factor = s + c;
                    int amp = wheel->ripple_amp;
                    int ripple;
                    factor /= 8;
                    ripple = FMUL32(factor, amp);
                    factor = surface_ripple_scale[wheel->surface];
                    wheel->ripple_height = FMUL32(ripple, factor);
                } else {
                    wheel->ripple_height = 0;
                }
            } else {
                wheel->ripple_height = 0;
            }
        }
        if (hits)
            car->flags_3a |= 16;
        else
            car->flags_3a &= ~16;
    }
}
