#include "tuning/car_setup.h"
#include "physics/engine_curve.h"
#include "tuning/setup_suspension.h"
#include "../gtmain_internal.h"

struct CarParts;

int setup_load_front_stabilizer(void)
{
    unsigned short n;
    int step;
    StabilizerPart *rec;

    n = tune_car_part_at_offset((TuneCar *)g_gtmain_tune_car_record_ptr, (k_gtmain_car_part_slot_offsets - 15)[g_gtmain_tune_active_part_id]);
    step = 0;
    if (n == 0) {
        setup_select_items[4].flags |= 0x20;
    } else {
        rec = (StabilizerPart *)(n * sizeof(StabilizerPart) + car_db_section_ptr(PART_TABLE_STABILIZER_F));
        step = setup_value_to_level(rec[-1].range.min, rec[-1].range.max, (*(CarSpec **)g_gtmain_tune_car_spec_ptr)->stabilizer_f, rec[-1].levels) + 1;
        setup_select_items[4].flags &= 0x1f;
    }
    g_gtmain_setup_suspension_rows[4].front = step;
    return 1;
}

int setup_load_rear_stabilizer(void)
{
    int category;
    unsigned short part;
    int step;
    StabilizerPart *rec_end;
    int scaled;
    unsigned char flags;

    category = *(short *)&g_gtmain_tune_active_part_id;
    part = tune_car_part_at_offset((TuneCar *)g_gtmain_tune_car_record_ptr, (k_gtmain_car_part_slot_offsets - 15)[category]);
    if (part != 0) {
        rec_end = (StabilizerPart *)(part * sizeof(StabilizerPart) + car_db_section_ptr(PART_TABLE_STABILIZER_R));
        scaled = setup_value_to_level(rec_end[-1].range.min, rec_end[-1].range.max, (*(CarSpec **)g_gtmain_tune_car_spec_ptr)->stabilizer_r, rec_end[-1].levels);
        flags = setup_select_items[4].flags;
        step = scaled + 1;
        setup_select_items[4].flags = (unsigned char)(flags & 0x1f);
    } else {
        step = 0;
    }
    g_gtmain_setup_suspension_rows[4].rear = step;
    return 1;
}
