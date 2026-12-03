/* Points the header of the block after a car model's meshes at its two arrays;
 * returns the end of the block. */
#include "gtmenu_internal.h"

typedef struct {
    unsigned short primary_record_count;   /* 24-byte entries at primary_records */
    unsigned short secondary_record_count; /* 32-byte entries at secondary_records */
    unsigned char header_reserved[20];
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
