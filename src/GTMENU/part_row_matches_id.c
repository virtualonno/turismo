/* Tests whether a part row's car id field holds the given car id. */
static unsigned char k_gtmenu_part_carid_offsets[24] = {
    0x10, 0x04, 0x0a, 0x06, 0x10, 0x10, 0x10, 0x04, 0x32, 0x10, 0x02, 0x10,
    0x10, 0x10, 0x04, 0x0e, 0x04, 0x04, 0x36, 0x04, 0x1a, 0x00, 0x00, 0x00,
};
asm("\t.globl\tk_gtmenu_part_stage_off_biased\nk_gtmenu_part_stage_off_biased = k_gtmenu_part_carid_offsets + 9\n");
extern unsigned char k_gtmenu_part_carid_off_biased[];
struct DbHdr;
char *table_row(int table, int id, struct DbHdr *db);

static int part_row_matches_id(int car_id, int table, int id, void *db)
{
    int row_car_id;

    row_car_id = *(short *)(table_row(table, id, db) + k_gtmenu_part_carid_off_biased[table]);
    return car_id == row_car_id;
}

static unsigned char k_gtmenu_part_stage_offsets[24] = {
    0x00, 0x03, 0x08, 0x08, 0x00, 0x12, 0x00, 0x06, 0x01, 0x12, 0x01, 0x12,
    0x13, 0x00, 0x06, 0x00, 0x06, 0x06, 0x38, 0x06, 0x2b, 0x00, 0x00, 0x00,
};
asm("\t.globl\tk_gtmenu_part_text_off_biased\nk_gtmenu_part_text_off_biased = k_gtmenu_part_stage_offsets + 9\n");
extern int k_gtmenu_part_stage_off_biased;

static int part_row_get_flag(int table_id, int id, struct DbHdr *db)
{
    int flag;

    flag = *(char *)(table_row(table_id, id, db) + *(unsigned char *)((int)&k_gtmenu_part_stage_off_biased + table_id));
    return flag;
}

/* Finds a part row's text keys: each part table keeps them at its own offset in the row. */
static unsigned char k_gtmenu_part_text_offsets[24] = {
    0x18, 0x0c, 0x14, 0x10, 0x00, 0x18, 0x18, 0x0c, 0x3c, 0x18, 0x08, 0x1c,
    0x18, 0x18, 0x0c, 0x14, 0x0c, 0x0c, 0x40, 0x0c, 0x30, 0x00, 0x00, 0x00,
};
extern int k_gtmenu_part_text_off_biased;

int part_row_get_name_ref(int table, int id, int db)
{
    /* kept: indexing k_gtmenu_part_text_offsets[table - 15] relocates against the section and moves the data */
    return table_row(table, id, db) + *(unsigned char *)((int)&k_gtmenu_part_text_off_biased + table);
}
