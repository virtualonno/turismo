#include "model_lod.h"
#include "gtmenu_internal.h"
#include "model_square_lod_dists.h"

/* Squares each level of detail's switch distance, after dropping its low 14 bits. */

void model_square_lod_dists(ModelLodTable *table)
{
    int i;
    int count = table->count;

    for (i = 0; i < count; i++) {
        int dist = table->lods[i].dist >> 14;
        table->lods[i].dist = dist * dist;
    }
}

/* Points the header of the block after a car model's meshes at its two arrays;
 * returns the end of the block. */

typedef struct {
    unsigned short primary_record_count;   /* 24-byte entries at primary_records */
    unsigned short secondary_record_count; /* 32-byte entries at secondary_records */
    unsigned char pad_0[20];
    char *primary_records;
    char *secondary_records;
} WheelData;

void *model_relocate_wheel_data(char *p)
{
    WheelData *wheel = (WheelData *)p;

    p += sizeof(WheelData);
    wheel->primary_records = p;
    p += wheel->primary_record_count * 24;
    wheel->secondary_records = p;
    return p + (wheel->secondary_record_count << 5);
}
