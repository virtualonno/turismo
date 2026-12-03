/* Relocates a model set's tail block: a 32-byte header, then the 24-byte and 32-byte record
   arrays its two counts size. */
#include "car_model_render.h"

void *model_relocate_tail(char *p)
{
    ModelTailBlock *tail = (ModelTailBlock *)p;

    p += sizeof(ModelTailBlock);
    tail->compact_records = p;
    p += tail->compact_record_count * 24;
    tail->wide_records = p;
    return p + tail->wide_record_count * 32;
}
asm("\t.globl\tmodel_tail_relocate\nmodel_tail_relocate = model_relocate_tail\n");
