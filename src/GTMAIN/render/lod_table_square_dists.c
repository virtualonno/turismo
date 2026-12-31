/* Turns a model table's level-of-detail distances into squared distances after loading. */

/* dist is q14 as loaded, an integer square after model_lod_square_dists. */
#include "../gtmain_internal.h"

void model_lod_square_dists(ModelLodTable *table)
{
    int i;
    int count = table->count;

    for (i = 0; i < count; i++) {
        int dist = table->lods[i].dist >> 14;
        table->lods[i].dist = dist * dist;
    }
}

