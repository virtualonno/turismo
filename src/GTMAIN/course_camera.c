#include <sys/types.h>
#include <libgte.h>
#include "camera_path.h"
#include "race_camera.h"
#include "track_node.h"

/* Course camera: find the camera event the followed car is in and place the camera by its type. */


extern int *g_gtmain_track_nodes_ptr;
void camera_cycle_car(RaceCamera *cam, int buttons);
void camera_place_path(RaceCamera *cam);
void camera_place_fixed(RaceCamera *cam);
void camera_place_preset(RaceCamera *cam);
void camera_place_zoom(RaceCamera *cam);
void camera_update_car(char *cam);
CameraEvent *camera_event_find(int lap, int course_dist);

void camera_update_course(RaceCamera *cam)
{
    unsigned short pressed;
    CarSlot *car;
    int lap;
    CameraEvent *event;
    int dist;
    int end;
    int start;
    int course_len;
    int type;

    pressed = cam->controller->raw.trig;
    car = cam->car;
    camera_cycle_car(cam, pressed);
    lap = car->phys.lap;
    event = camera_event_find(lap, car->phys.course_dist);
    if (event == 0) {
        camera_update_car((char *)cam);
    } else {
        dist = car->phys.course_dist;
        end = event->end;
        start = event->start;
        course_len = ((struct TrackNodes *)g_gtmain_track_nodes_ptr)->length;
        if (end < start) {
            end += course_len;
        }
        if (dist < start) {
            dist += course_len;
        }
        end -= start;
        dist -= start;
        if (end != 0) {
            g_gtmain_camera_event_frac_q12 = ((long long)dist * 0x1000) / end;
        } else {
            g_gtmain_camera_event_frac_q12 = 0;
        }
        type = event->type;
        camera_event = event;
        switch (type) {
        case CAMERA_EVENT_PATH:
            camera_place_path(cam);
            break;
        case CAMERA_EVENT_FIXED:
            camera_place_fixed(cam);
            break;
        case CAMERA_EVENT_PRESET:
            camera_place_preset(cam);
            break;
        case CAMERA_EVENT_ZOOM:
            camera_place_zoom(cam);
            break;
        }
    }
}

/* Length of a vector in units of 1024 coordinate steps. */


int fixed_sqrt(unsigned int value, int fraction);

int camera_distance(VECTOR *dir)
{
    int x;
    int y;
    int z;

    x = dir->vx >> 10;
    y = dir->vy >> 10;
    z = dir->vz >> 10;
    return fixed_sqrt(x * x + y * y + z * z, 0);
}

/* Evaluate a linear camera path. */


int vec3_lerp_q12(int *dst, int *a, int *b, int t);

void camera_path_linear(LinePath *path, Vec3i *out)
{
    int i;
    int total = 0;
    int count = path->path.count;
    int rem;
    int t;

    for (i = 0; i < count; i++) {
        total += path->segs[i].weight;
    }
    if (total == 0 || count < 2) {
        *out = path->segs[0].pos;
        return;
    }
    rem = (int)(((long long)total * g_gtmain_camera_event_frac_q12) >> 12);
    for (i = 0; i < count - 1; i++) {
        total = path->segs[i + 1].weight;
        if (rem < total) {
            break;
        }
        rem -= total;
    }
    if (total != 0) {
        t = ((long long)rem * 4096) / total;
    } else {
        t = 0;
    }
    if (t < 0) {
        t = 0;
    } else if (t >= 4096) {
        t = 4096;
    }
    vec3_lerp_q12(&out->x, &path->segs[i].pos.x, &path->segs[i + 1].pos.x, t);
}

/* Evaluate a cubic camera path. */


void camera_path_spline(SplinePath *path, Vec3i *out)
{
    int i;
    int total = 0;
    int count = path->path.count;
    int rem;
    int t, u1, u2, u3;
    SplineSeg *seg;

    for (i = 0; i < count; i++) {
        total += path->segs[i].weight;
    }
    if (total == 0 || count < 2) {
        *out = path->segs[0].pos;
        return;
    }
    rem = (int)(((long long)total * g_gtmain_camera_event_frac_q12) >> 12);
    for (i = 0; i < count; i++) {
        total = path->segs[i].weight;
        if (rem < total) {
            break;
        }
        rem -= total;
    }
    if (total != 0) {
        t = ((long long)rem * 4096) / total;
    } else {
        t = 0;
    }
    if (t < 0) {
        t = 0;
    } else if (t >= 4096) {
        t = 4096;
    }
    u1 = t << 12;
    u2 = (int)(((long long)u1 * u1) >> 24);
    u3 = (int)(((long long)u2 * u1) >> 24);
    seg = &path->segs[i];
    out->x = seg->pos.x + (int)((((long long)seg->scale) *
        ((((long long)u3 * seg->cx[0]) >> 24) +
         (((long long)u2 * seg->cx[1]) >> 24) +
         (((long long)u1 * seg->cx[2]) >> 24))) >> 24);
    out->y = seg->pos.y + (int)((((long long)seg->scale) *
        ((((long long)u3 * seg->cy[0]) >> 24) +
         (((long long)u2 * seg->cy[1]) >> 24) +
         (((long long)u1 * seg->cy[2]) >> 24))) >> 24);
    out->z = seg->pos.z + (int)((((long long)seg->scale) *
        ((((long long)u3 * seg->cz[0]) >> 24) +
         (((long long)u2 * seg->cz[1]) >> 24) +
         (((long long)u1 * seg->cz[2]) >> 24))) >> 24);
}
