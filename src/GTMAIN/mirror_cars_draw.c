/* Draws the cars in the rear-view mirror: each car in the camera sort after the first, out to
   the mirror's draw distance. */
#include "race_car_render_pass.h"
#include "gtmain_internal.h"

struct CarRenderInput {
    struct CarRenderInput *next;
    char before_dist_padding[0x894];
    unsigned int dist;
};

void draw_mirror_cars(void *view, int ot)
{
    RaceCarRenderPass *out;
    struct CarRenderInput *car;
    int i;

    i = 0;
    car = (struct CarRenderInput *)g_gtmain_car_render_sort_head;
    out = view;
    out->base = ot + 16;
    out->image = -1;
    out->count = 0;
    for (; car != 0; car = car->next, i++) {
        if (i != 0) {
            if (car->dist > 0x95FFFF)
                break;
            draw_car_model((struct CarModelRenderCtx *)out, car, 2);
        }
    }
}
