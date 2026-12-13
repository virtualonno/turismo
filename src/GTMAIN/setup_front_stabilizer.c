#include "car_setup.h"
#include "engine_curve.h"

extern short g_gtmain_setup_stabilizer_front;
extern char g_gtmain_setup_stabilizer_item[];
extern unsigned char k_gtmain_car_part_slot_offsets[];
extern short g_gtmain_tune_active_part_id;
extern char g_gtmain_tune_car_spec_ptr[];
struct CarParts;
extern struct CarParts *g_gtmain_tune_car_record_ptr;
int car_db_section_ptr(int table);
int setup_value_to_level(int min_val, int max_val, int value, int levels);

int setup_load_front_stabilizer(void)
{
    unsigned short n;
    int step;
    StabilizerPart *rec;

    n = *(unsigned short *)((char *)g_gtmain_tune_car_record_ptr + (k_gtmain_car_part_slot_offsets - 15)[g_gtmain_tune_active_part_id]);
    step = 0;
    if (n == 0) {
        g_gtmain_setup_stabilizer_item[0] |= 0x20;
    } else {
        rec = (StabilizerPart *)(n * sizeof(StabilizerPart) + car_db_section_ptr(PART_TABLE_STABILIZER_F));
        step = setup_value_to_level(rec[-1].range.min, rec[-1].range.max, (*(CarSpec **)g_gtmain_tune_car_spec_ptr)->stabilizer_f, rec[-1].levels) + 1;
        g_gtmain_setup_stabilizer_item[0] &= 0x1f;
    }
    g_gtmain_setup_stabilizer_front = step;
    return 1;
}

extern short g_gtmain_setup_stabilizer_rear;

int setup_load_rear_stabilizer(void)
{
    int category;
    unsigned short part;
    int step;
    StabilizerPart *rec_end;
    int scaled;
    unsigned char flags;

    category = *(short *)&g_gtmain_tune_active_part_id;
    part = *(unsigned short *)((char *)g_gtmain_tune_car_record_ptr + (k_gtmain_car_part_slot_offsets - 15)[category]);
    if (part != 0) {
        rec_end = (StabilizerPart *)(part * sizeof(StabilizerPart) + car_db_section_ptr(PART_TABLE_STABILIZER_R));
        scaled = setup_value_to_level(rec_end[-1].range.min, rec_end[-1].range.max, (*(CarSpec **)g_gtmain_tune_car_spec_ptr)->stabilizer_r, rec_end[-1].levels);
        flags = *(unsigned char *)g_gtmain_setup_stabilizer_item;
        step = scaled + 1;
        *(char *)g_gtmain_setup_stabilizer_item = (char)(flags & 0x1f);
    } else {
        step = 0;
    }
    g_gtmain_setup_stabilizer_rear = step;
    return 1;
}
