/* Points a model set's tail block at its two record lists, which follow its
   32-byte header; returns the end of the block. */
#include "car_model_render.h"
#include "gtos_internal.h"

void *model_tail_relocate(char *p)
{
    ModelTailBlock *tail = (ModelTailBlock *)p;

    p += sizeof *tail;
    tail->compact_records = p;
    p += tail->compact_record_count * 24;
    tail->wide_records = p;
    return p + (tail->wide_record_count << 5);
}
