/* Tells whether a part-table row belongs to a car: each part category from 15 on holds the
   row's car id at its own offset. */
extern unsigned char k_gtmain_part_car_id_offsets[];
struct DbHdr;
char *table_row(int table, int id, struct DbHdr *db);
int gtmain_part_fits_car(int car_id, int category, int part, int db)
{
    int row_car_id;

    row_car_id = *(short *)(table_row(category, part, db) + k_gtmain_part_car_id_offsets[category - 15]);
    return car_id == row_car_id;
}
asm("\t.globl\tpart_fits_car\npart_fits_car =gtmain_part_fits_car\n");
static unsigned char k_gtmain_part_car_id_offsets[24] = { 0x10, 0x04, 0x0a, 0x06, 0x10, 0x10, 0x10, 0x04, 0x32, 0x10, 0x02, 0x10, 0x10, 0x10, 0x04, 0x0e, 0x04, 0x04, 0x36, 0x04, 0x1a, 0x00, 0x00, 0x00 };

extern unsigned char k_gtmain_part_stage_offsets[];

int part_stage(int part_category, int id, struct DbHdr *db)
{
    int stage;

    stage = *(char *)(table_row(part_category, id, db) + k_gtmain_part_stage_offsets[part_category - 15]);
    return stage;
}
asm("\t.globl\tpart_get_type\npart_get_type = part_stage\n");
static unsigned char k_gtmain_part_stage_offsets[24] = { 0x00, 0x03, 0x08, 0x08, 0x00, 0x12, 0x00, 0x06, 0x01, 0x12, 0x01, 0x12, 0x13, 0x00, 0x06, 0x00, 0x06, 0x06, 0x38, 0x06, 0x2b, 0x00, 0x00, 0x00 };

/* Part database: the text references in a part row, at its table's offset (tables 15 on). */
extern unsigned char k_gtmain_part_text_offsets[];

int part_info_ptr(int table, int id, int db)
{
    return table_row(table, id, db) + k_gtmain_part_text_offsets[table - 15];
}
unsigned char k_gtmain_part_text_offsets[24] = { 0x18, 0x0c, 0x14, 0x10, 0x00, 0x18, 0x18, 0x0c, 0x3c, 0x18, 0x08, 0x1c, 0x18, 0x18, 0x0c, 0x14, 0x0c, 0x0c, 0x40, 0x0c, 0x30, 0x00, 0x00, 0x00 };
unsigned char k_gtmain_car_part_slot_offsets[24] = { 0x04, 0x06, 0x08, 0x0a, 0x0c, 0x0e, 0x10, 0x12, 0x14, 0x16, 0x18, 0x1a, 0x1c, 0x1e, 0x20, 0x22, 0x24, 0x26, 0x28, 0x2a, 0x2c, 0x00, 0x00, 0x00 };

asm("\t.globl k_gtmain_car_part_field_offsets\nk_gtmain_car_part_field_offsets = k_gtmain_part_text_offsets + 9\n");
#if defined(VERSION_US) || defined(VERSION_EU)
asm("\t.globl k_gtmain_part_category_offset_alias\nk_gtmain_part_category_offset_alias = k_gtmain_part_text_offsets + 9\n");
#endif
