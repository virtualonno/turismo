#include "part_table.h"
#include "gtos_internal.h"
/* Row lookup in the car and part database. */

char *table_row(int table, int id, struct DbHdr *db)
{
    struct Tab *tab = (struct Tab *)((char *)db + db->ents[table].off);
    return tab->data + (id - 1) * tab->stride;
}

/* Whether a part's database row names the given car. */

extern unsigned char part_car_offset[24];

int part_fits_car(int car, int category, int part, int data)
{
    int id;

    id = *(short *)(table_row(category, part, (struct DbHdr *)data) + part_car_offset[category - 15]);
    return (unsigned char)((car ^ id) == 0);
}

/* Byte offset of the car id in each category's part row, from category 15. */
static unsigned char part_car_offset[24] = {
    0x10, 0x04, 0x0a, 0x06, 0x10, 0x10, 0x10, 0x04, 0x32, 0x10, 0x02, 0x10,
    0x10, 0x10, 0x04, 0x0e, 0x04, 0x04, 0x36, 0x04, 0x1a, 0x00, 0x00, 0x00,
};

/* Car parts: the type byte of a part's record. */
static unsigned char k_gtos_part_type_byte_offsets[24];

int part_get_type(int category, int part, char *data)
{
    return *(table_row(category, part, data) + k_gtos_part_type_byte_offsets[category - 15]);
}

static unsigned char k_gtos_part_type_byte_offsets[24] = {
    0x00, 0x03, 0x08, 0x08, 0x00, 0x12, 0x00, 0x06, 0x01, 0x12, 0x01, 0x12,
    0x13, 0x00, 0x06, 0x00, 0x06, 0x06, 0x38, 0x06, 0x2b, 0x00, 0x00, 0x00,
};

/* Car parts: a field of a part's record at a per-category offset; nothing calls it. */
extern unsigned char k_gtos_part_field_offset_table[];

static char *part_get_field_ptr(int category, int part, char *data)
{
    return table_row(category, part, data) + k_gtos_part_field_offset_table[category - 15];
}
