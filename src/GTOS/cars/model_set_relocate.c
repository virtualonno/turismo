/* Relocates a loaded model set: each model's parts, the shared tail block, then each model's CLUT. */
#include <sys/types.h>
#include <libgte.h>
#include "car/car_model_render.h"
#include "render/model.h"
#include "../gtos_internal.h"

void model_set_relocate(char *base, unsigned int clut)
{
    struct ModelSet *set = (struct ModelSet *)base;
    int i;
    int count = set->count;
    char *p = base + (64 + count * 8);

    for (i = 0; i < count; i++) {
        set->entries[i].model = (struct Model *)p;
        p = model_relocate(p);
    }
    model_lod_square_dists((ModelLodTable *)&set->count);
    set->tail = p;
    model_relocate_tail(p);
    for (i = 0; i < count; i++) {
        model_set_clut(set->entries[i].model, clut);
    }
}
