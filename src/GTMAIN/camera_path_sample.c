#include "camera_path.h"
#include "race_camera.h"
#include "vector_math.h"
#include "gtmain_internal.h"
#include "camera_path_sample.h"
/* Sample a camera path in the format selected by its header. */

void camera_sample_path(Vec3i *out, CameraPath *path)
{
    unsigned short type;

    type = path->type;
    switch (type) {
    case CAMERA_PATH_LINEAR:
        camera_path_linear((LinePath *)path, out);
        break;
    case CAMERA_PATH_SPLINE:
        camera_path_spline((SplinePath *)path, out);
        break;
    }
}

/* Course camera: move along the event's path, aim at the car and blend the projection distance. */

typedef struct PathCameraEvent {
    CameraEvent event;
    unsigned short dist_start;
    unsigned short dist_end;
    unsigned char pad_0[4];
    CameraPath path;
} PathCameraEvent;

int update_course_sector(int sector, int *pos);

void camera_place_path(RaceCamera *cam)
{
    int *pos;
    PathCameraEvent *event;
    CarSlot *car;
    VECTOR dir;
    int dist_start;
    int dist;

    pos = &cam->pos.x;
    event = (PathCameraEvent *)camera_event;
    car = cam->car;
    camera_sample_path((Vec3i *)pos, &event->path);
    cam->track_pos = update_course_sector(event->event.sector, pos);
    dir.vx = car->pose[0].pos.x - cam->pos.x;
    dir.vy = car->pose[0].pos.y - cam->pos.y;
    dir.vz = car->pose[0].pos.z - cam->pos.z;
    dir.vy += 0xcccc;
    rotation_from_direction(&cam->mat, &dir.vx);
    dist_start = event->dist_start;
    dist = event->dist_end - dist_start;
    dist *= g_gtmain_camera_event_frac_q12;
    dist >>= 12;
    dist += dist_start;
    camera_set_projection((CameraView *)cam, dist);
}
