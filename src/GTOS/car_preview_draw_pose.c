#include "gt_render.h"
#include "gtos_internal.h"


static void car_preview_draw_pose(struct Obj *obj, int ot, int cx, int cy, int y_offset, int car, int uv_tpage, unsigned short uv_clut, int env_tpage, unsigned short env_clut, int depth, int gte_x, int gte_y)
{
    car_preview_draw(ot, cx, cy, 0, 0, 0, obj->rx, obj->ry, obj->rz, obj->x, obj->y, obj->z, y_offset, car, uv_tpage, uv_clut, env_tpage, env_clut, depth, gte_x, gte_y);
}
