/* Puts a car into the render list, sorted out from the active camera, and works out its
 * distance and scale from the camera. */
#include "hw/psx_intrinsics.h"
#include "../race_camera.h"
#include "../gtmain_internal.h"

asm("\t.extern\tg_gtmain_car_render_sort_head, 4\n");

void sort_car_by_camera_distance(CarSlot *car)
{
    RaceCamera *cam;
    /* kept: GCC 2.7.2 global-alloc diverges across sort_car_by_camera_distance when dx is unpinned. */
    register int dx __asm__("$4");
    int dy;
    int z_delta;
    int dz;
    unsigned int dist;
    int flag;
    unsigned int scale;
    CarSlot *next;
    CarSlot *prev;

    cam = (RaceCamera *)g_gtmain_active_camera_ptr;
    dx = car->camera_delta[0] = car->pose[0].pos.x - cam->pos.x;
    dy = car->camera_delta[1] = car->pose[0].pos.y - cam->pos.y;
    z_delta = car->camera_delta[2] = car->pose[0].pos.z - cam->pos.z;
    if (dx < 0) dx = -dx;
    dz = z_delta;
    if (dy < 0) dy = -dy;
    if (dz < 0) dz = -dz;
    if (dx < dy) { dist = dx; dx = dy; dy = dist; }
    if (dx < dz) { dist = dx; dx = dz; dz = dist; }
    if (dy < dz) { dist = dy; dy = dz; dz = dist; }
    dist = dx;
    dist += dy >> 1;
    z_delta = dz >> 2;
    dist += z_delta;
    scale = dist >> 16;

    /* Select the scale numerator for the car and replay mode. */
    flag = 0;
    dz = 0x80000;
    if (replay_mode == 0) {
        switch (car->driver) {
        case 1:
        case 2:
            break;
        default:
            dz = 0x18000;
            flag = 1;
            break;
        }
    }
    MIPS_DIV_START(dz, scale + 1);
    next = (CarSlot *)g_gtmain_car_render_sort_head;
    prev = 0;
    car->camera_dist = dist;
    for (; next != 0; next = next->render_next) {
        if (dist < next->camera_dist)
            break;
        prev = next;
    }
    if (prev == 0)
        g_gtmain_car_render_sort_head = (int)car;
    else
        prev->render_next = car;
    MIPS_MFLO(scale);
    car->render_next = next;
    if (scale > 0x4000)
        scale = 0x4000;
    if (flag && scale < 0x400)
        scale = 0;
    car->camera_scale = scale;
}
