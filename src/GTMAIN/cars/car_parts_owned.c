#include "../gtmain_internal.h"
#include "parts/part_row_layout.h"
#include "parts/part_table.h"
#include "../gtmain_data_externs.h"

/* Tells whether a part-table row belongs to a car: each part category from 15 on holds the
   row's car id at its own offset. */
static unsigned char k_gtmain_part_car_id_offsets[];
struct DbHdr;
int gtmain_part_fits_car(int car_id, int category, int part, struct DbHdr *db)
{
    int row_car_id;

    row_car_id = ((short *)(table_row(category, part, db) + k_gtmain_part_car_id_offsets[category - 15]))[0];
    return car_id == row_car_id;
}

static unsigned char k_gtmain_part_car_id_offsets[24] = { PART_CAR_ID_OFFSETS };

static unsigned char k_gtmain_part_stage_offsets[];

int part_stage(int part_category, int id, struct DbHdr *db)
{
    int stage;

    stage = ((char *)(table_row(part_category, id, db) + k_gtmain_part_stage_offsets[part_category - 15]))[0];
    return stage;
}

static unsigned char k_gtmain_part_stage_offsets[24] = { PART_STAGE_OFFSETS };

/* Part database: the text references in a part row, at its table's offset (tables 15 on). */

int part_info_ptr(int table, int id, int db)
{
    return (int)(table_row(table, id, (struct DbHdr *)db) + k_gtmain_part_text_offsets[table - 15]);
}
unsigned char k_gtmain_part_text_offsets[24] = { PART_TEXT_OFFSETS };
unsigned char k_gtmain_car_part_slot_offsets[24] = { CAR_PART_SLOT_OFFSETS };

/* Owned parts: one bitmap per part category from 15 on, bit part - 1 set when that part is owned. */

static unsigned short k_gtmain_part_bitmap_offsets[22];

/* The bitmap of category in the owned-parts block at owned. */
int part_owned_bits(int owned, int category)
{
    return owned + k_gtmain_part_bitmap_offsets[category - 15];
}

/* Parts in each category's bitmap; nothing reads this table. */
static unsigned short k_gtmain_part_bitmap_bits[22] = { PART_BITMAP_BITS };
/* Byte offset of each category's bitmap in the owned-parts block. */
static unsigned short k_gtmain_part_bitmap_offsets[22] = { PART_BITMAP_OFFSETS };
