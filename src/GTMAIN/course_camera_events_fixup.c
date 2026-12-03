#include "race_camera.h"
#include "gtmain_internal.h"

struct CourseCameraEventTable {
    unsigned short count;
    unsigned short pad;
    unsigned char *ptrs[1];
};
unsigned char *course_fixup_camera_events(struct CourseCameraEventTable *tbl)
{
    int n = tbl->count;
    unsigned char *p = (unsigned char *)&tbl->ptrs[n];
    int i;
    for (i = 0; i < n; i++) {
        tbl->ptrs[i] = p;
        switch (*(unsigned short *)p) {
        case CAMERA_EVENT_PATH:
            p = course_skip_camera_path(p + 24);
            break;
        case CAMERA_EVENT_FIXED:
            p += 40;
            break;
        case CAMERA_EVENT_PRESET:
            p += 20;
            break;
        case CAMERA_EVENT_ZOOM:
            p = course_skip_camera_path(p + 28);
            break;
        }
    }
    return p;
}
