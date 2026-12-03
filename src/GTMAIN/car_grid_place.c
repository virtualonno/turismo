#include "gtmain_internal.h"

typedef struct {
    int x, y, z;
} GridPlacePos;

typedef struct {
    unsigned char before_sector_padding[20];
    int f014;
    unsigned char before_pos_padding[2204];
    GridPlacePos pos;
    short pitch;
    unsigned short yaw;
    short roll;
    unsigned char before_model_padding[90];
    void *f920;
} GridPlaceCarSlot;


int car_model_front_overhang();
GridPlacePos *course_grid_pos();
int course_grid_angle();
int update_course_sector();

void place_car_on_grid(GridPlaceCarSlot *car, int grid_slot, int course)
{
    int stack_pad[2]; /* kept: preserves the 48-byte stack frame without a volatile scalar */
    int d;
    int i;
    int s;
    int c;
    long long sx;
    long long sz;
    car->pos = *course_grid_pos(grid_slot);
    car->yaw = course_grid_angle();
    car->pitch = 0;
    car->roll = 0;
    if (car->f920 != 0) {
        d = car_model_front_overhang(car->f920);
        i = car->yaw & 0xfff;
        s = gt_sin_tbl[i];
        sx = (long long)d * s;
        c = gt_cos_tbl[i];
        sz = (long long)d * c;
        car->pos.x -= sx >> 12;
        car->pos.z -= sz >> 12;
    }
    car->f014 = update_course_sector(course, &car->pos);
}
