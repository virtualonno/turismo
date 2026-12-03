#include "gt_render.h"
#include "gtmain_internal.h"
/* Sets a spinning model's start pose: its rotation, its position and the
 * halfword after the position. */

typedef struct SpinObject {
    short rot[3];
    short rot_align_padding;
    int pos[3];
    short f14;
} SpinObject;

void pad_info_act_gtos_alias(SpinObject *obj)
{
    obj->rot[0] = 0x4c0;
    obj->rot[1] = 0x6a0;
    obj->pos[1] = 12000;
    obj->rot[2] = 0;
    obj->pos[0] = 0;
    obj->pos[2] = -864000;
    obj->f14 = 120;
}

struct SpinObjUpdate {
    short rx, ry, rz, pad;
    int x, y, z;
    short cnt;
};

void spin_object_update(struct SpinObjUpdate *obj, int idle_spin)
{
    if (obj->cnt > 0) {
        obj->rx = (obj->rx + 24) & 0xfff;
        obj->ry = (obj->ry + 20) & 0xfff;
        obj->rz = obj->rz & 0xfff;
        obj->cnt--;
        obj->x = obj->x;
        obj->y -= 100;
        obj->z += 7200;
    } else if (idle_spin != 0) {
        obj->ry = (obj->ry + 12) & 0xfff;
    }
}

void render_menu_model(int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, unsigned short, int, unsigned short, int, int, int);

void spin_object_draw(struct Obj *obj, int ot, int x, int y, int a4, int a5, int a6, unsigned short a7, int a8, unsigned short a9, int a10, int a11, int a12)
{
    render_menu_model(ot, x, y, 0, 0, 0, obj->rx, obj->ry, obj->rz, obj->x, obj->y, obj->z, a4, a5, a6, a7, a8, a9, a10, a11, a12);
}
