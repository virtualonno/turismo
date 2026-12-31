#include "render/render_decls.h"
#include "../gtos_internal.h"
#include "car/car_model_render.h"

/* Model set: squares each level of detail's switch distance, after dropping its low 14 bits. */

void model_lod_square_dists(ModelLodTable *lod_table)
{
    int i;
    int n = lod_table->count;

    for (i = 0; i < n; i++) {
        int dist = lod_table->lods[i].dist >> 14;
        lod_table->lods[i].dist = dist * dist;
    }
}

/* Points a model set's tail block at its two record lists, which follow its
   32-byte header; returns the end of the block. */

char *model_relocate_tail(char *p)
{
    ModelTailBlock *tail = (ModelTailBlock *)p;

    p += sizeof *tail;
    tail->compact_records = p;
    p += tail->compact_record_count * 24;
    tail->wide_records = p;
    return p + (tail->wide_record_count << 5);
}
