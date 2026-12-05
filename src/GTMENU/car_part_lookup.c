#include "gtmenu_internal.h"

/* Tests whether a part row's car id field holds the given car id. */
unsigned char k_gtmenu_part_carid_offsets[24] = {
    0x10, 0x04, 0x0a, 0x06, 0x10, 0x10, 0x10, 0x04, 0x32, 0x10, 0x02, 0x10,
    0x10, 0x10, 0x04, 0x0e, 0x04, 0x04, 0x36, 0x04, 0x1a, 0x00, 0x00, 0x00,
};
struct DbHdr;
char *table_row(int table, int id, struct DbHdr *db);

static int part_row_matches_id(int car_id, int table, int id, void *db)
{
    int row_car_id;

    row_car_id = *(short *)(table_row(table, id, db) + k_gtmenu_part_carid_offsets[table - 15]);
    return car_id == row_car_id;
}

unsigned char k_gtmenu_part_stage_offsets[24] = {
    0x00, 0x03, 0x08, 0x08, 0x00, 0x12, 0x00, 0x06, 0x01, 0x12, 0x01, 0x12,
    0x13, 0x00, 0x06, 0x00, 0x06, 0x06, 0x38, 0x06, 0x2b, 0x00, 0x00, 0x00,
};

static int part_row_get_flag(int table_id, int id, struct DbHdr *db)
{
    int flag;

    flag = *(char *)(table_row(table_id, id, db) + k_gtmenu_part_stage_offsets[table_id - 15]);
    return flag;
}

/* Finds a part row's text keys: each part table keeps them at its own offset in the row. */
unsigned char k_gtmenu_part_text_offsets[24] = {
    0x18, 0x0c, 0x14, 0x10, 0x00, 0x18, 0x18, 0x0c, 0x3c, 0x18, 0x08, 0x1c,
    0x18, 0x18, 0x0c, 0x14, 0x0c, 0x0c, 0x40, 0x0c, 0x30, 0x00, 0x00, 0x00,
};

int part_row_get_name_ref(int table, int id, int db)
{
    return table_row(table, id, db) + k_gtmenu_part_text_offsets[table - 15];
}

/* Owned-parts bitfield offsets (one bit per part, 21 part types from PART_ENGINE_BALANCE):
   unused byte table, per-type part counts, and cumulative byte offsets. */

unsigned int k_gtmenu_part_owned_bit_tables[28] = {
    0x0a080604, 0x12100e0c, 0x1a181614, 0x22201e1c, 0x2a282624, 0x0000002c,
    0x00a500a5, 0x01ef00a5, 0x00a500a5, 0x01ef00a5, 0x014a01ef, 0x01ef01ef,
    0x00a501ef, 0x00a50084, 0x01ef01ef, 0x060401ef, 0x00000294,
    0x00150000, 0x003f002a, 0x0092007d, 0x00bc00a7, 0x013800fa, 0x01a00162,
    0x021c01de, 0x02420231, 0x02950257, 0x031102d3, 0x000003d2,
};

int car_part_slot_ptr(int owned, int part)
{
    return owned + ((unsigned short *)((unsigned char *)k_gtmenu_part_owned_bit_tables + 0x26))[part];
}
