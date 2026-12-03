/* Per-frame render pose of a car: both physics poses converted, then shifted by the rotated
 * body offset, and the wheel positions placed from their suspension offsets. */
#include <sys/types.h>
#include <libgte.h>
#include "vector_math.h"
#include "car_pose.h"
#include "car_physics.h"
#include "gt_render.h"

typedef struct {
    Vec3i pos;
    SVECTOR offset;
    int f14;
} WheelPlacement;

typedef struct {
    char header_padding[20];
    int f014;
    char before_phys_padding[16];
    CarPhys phys;
    char before_wheel_placement_padding[0x7e8 - 40 - sizeof(CarPhys)];
    WheelPlacement wheel[4];
    char after_wheel_placement_padding[0x8ae - 0x848];
    short f8ae;
    char before_render_pose_padding[4];
    RenderPose pose[2];
    Vec3i old_pos;
    Vec3i delta;
} Car;

void rotation_from_matrix(SVECTOR *, MATRIX *);

void update_car_render_pose(Car *car)
{
    CarPhys *phys;
    int dx, dy, dz;
    int px, py, pz;
    int qx, qy, qz;
    int z_off;
    int m0, m1;
    WheelPhys *wp;
    WheelPlacement *wl;
    int i;

    car->f014 = car->phys.course_sector;
    car->old_pos = car->pose[0].pos;
    physics_to_render_pose(&car->pose[0], (PhysicsPose *)&car->phys.pos);
    physics_to_render_pose(&car->pose[1], (PhysicsPose *)&car->phys.body_pos);
    rotation_from_matrix(&car->pose[0].rot, (MATRIX *)car->pose[0].m);

    phys = &car->phys;
    {
        int *m = (volatile int *)car->pose[0].m;
        int raw_z = car->phys.cfg.c418;
        int m_init = m[0];
        z_off = -raw_z;
        /* kept: block sched2 from hoisting m[1] ahead of -c418 across the 3-cycle load-use delay */
        __asm__ volatile ("" : "=r"(z_off) : "0"(z_off));
        m1 = m[1];
        __asm__ volatile ("ctc2 %0, $0" : : "r"(m_init));
        m0 = m[2];
        __asm__ volatile ("ctc2 %0, $1" : : "r"(m1));
        m1 = m[3];
        __asm__ volatile ("ctc2 %0, $2" : : "r"(m0));
        m0 = m[4];
        __asm__ volatile ("ctc2 %0, $3" : : "r"(m1));
        __asm__ volatile ("ctc2 %0, $4" : : "r"(m0));
    }
    __asm__ volatile (".set noreorder; mtc2 %0, $0; mtc2 %1, $1; .set reorder"
                      : : "r"(0), "r"(z_off));
    GTE_RTV0_SF0();

    px = car->pose[0].pos.x;
    py = car->pose[0].pos.y;
    pz = car->pose[0].pos.z;
    GTE_MFC2(25, dx);
    GTE_MFC2(26, dy);
    GTE_MFC2(27, dz);
    dx >>= 8;
    dy >>= 8;
    dz >>= 8;
    wp = car->phys.w;
    wl = car->wheel;
    qx = car->pose[1].pos.x;
    qy = car->pose[1].pos.y;
    qz = car->pose[1].pos.z;
    px += dx;
    py += dy;
    pz += dz;
    qx += dx;
    qy += dy;
    qz += dz;
    car->pose[0].pos.x = px;
    car->pose[0].pos.y = py;
    car->pose[0].pos.z = pz;
    car->pose[1].pos.x = qx;
    car->pose[1].pos.y = qy;
    car->pose[1].pos.z = qz;

    for (i = 0; i < 4; i++) {
        int comp, w0e;

        comp = wp->comp;
        w0e = wp->w0e;
        wl->offset.vy = w0e - comp;
        __asm__ volatile (".set noreorder; lwc2 $0, %0; lwc2 $1, %1; .set reorder"
                          : : "m"(((int *)&wl->offset)[0]), "m"(((int *)&wl->offset)[1]));
        GTE_RTV0_SF0();
        GTE_MFC2(25, dx);
        GTE_MFC2(26, dy);
        GTE_MFC2(27, dz);
        dx = px + (dx >> 8);
        dy = py + (dy >> 8);
        dz = pz + (dz >> 8);
        wp++;
        wl->pos.x = dx;
        wl->pos.y = dy;
        wl->pos.z = dz;
        wl++;
    }

    vector_subtract(&car->delta.x, &car->pose[0].pos.x, &car->old_pos.x);
    car->f8ae = (phys->w[0].skid_volume + phys->w[1].skid_volume +
                 phys->w[2].skid_volume + phys->w[3].skid_volume) * 32;
}
