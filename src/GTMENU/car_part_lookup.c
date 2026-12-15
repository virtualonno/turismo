#include "gtmenu_internal.h"
#include "part_row_layout.h"

/* Tests whether a part row's car id field holds the given car id. */
static unsigned char k_gtmenu_part_carid_offsets[24] = { PART_CAR_ID_OFFSETS };
struct DbHdr;
char *table_row(int table, int id, struct DbHdr *db);

static int part_row_matches_id(int car_id, int table, int id, void *db)
{
    int row_car_id;

    row_car_id = *(short *)(table_row(table, id, db) + k_gtmenu_part_carid_offsets[table - 15]);
    return car_id == row_car_id;
}

static unsigned char k_gtmenu_part_stage_offsets[24] = { PART_STAGE_OFFSETS };

static int part_row_get_flag(int table_id, int id, struct DbHdr *db)
{
    int flag;

    flag = *(char *)(table_row(table_id, id, db) + k_gtmenu_part_stage_offsets[table_id - 15]);
    return flag;
}

/* Finds a part row's text keys: each part table keeps them at its own offset in the row. */
static unsigned char k_gtmenu_part_text_offsets[24] = { PART_TEXT_OFFSETS };

int part_row_get_name_ref(int table, int id, int db)
{
    return table_row(table, id, db) + k_gtmenu_part_text_offsets[table - 15];
}

/* Owned-parts bitfield offsets (one bit per part, 21 part types from PART_ENGINE_BALANCE):
   unused byte table, per-type part counts, and cumulative byte offsets. */

static unsigned char k_gtmenu_car_part_slot_offsets[24] = { CAR_PART_SLOT_OFFSETS };
static unsigned short k_gtmenu_part_bitmap_bits[22] = { PART_BITMAP_BITS };
static unsigned short k_gtmenu_part_bitmap_offsets[22] = { PART_BITMAP_OFFSETS };

int car_part_slot_ptr(int owned, int part)
{
    return owned + k_gtmenu_part_bitmap_offsets[part - 15];
}
