/* The Western builds' setup screen: loads the front and rear stabilizer
   levels from the fitted stabilizer part. */
#include "../gtmain_internal.h"
#include "tuning/setup_suspension.h"
#include "../gtmain_data_externs.h"


int setup_load_front_stabilizer_west(void)
{
    unsigned short part;
    int step;
    unsigned char *rec;

    part = ((unsigned short *)(g_gtmain_tune_car_parts_ptr + (k_gtmain_car_part_slot_offsets - 15)[g_gtmain_tune_active_slot_index]))[0];
    step = 0;
    if (part == 0) {
        setup_select_items[4].flags |= 0x20;
    } else {
        rec = (unsigned char *)(part * 20 + car_db_section_ptr(0x1f));
        step = setup_value_to_level(rec[-0x12], rec[-0x11], g_gtmain_tune_car_setup_ptr[0x6f], rec[-0x13]) + 1;
        setup_select_items[4].flags &= 0x1f;
    }
    g_gtmain_setup_suspension_rows[4].front = step;
    return 1;
}

int setup_load_rear_stabilizer(void)
{
    unsigned short part;
    int step;
    unsigned char *rec;

    part = ((unsigned short *)(g_gtmain_tune_car_parts_ptr + (k_gtmain_car_part_slot_offsets - 15)[g_gtmain_tune_active_slot_index]))[0];
    if (part != 0) {
        rec = (unsigned char *)(part * 20 + car_db_section_ptr(0x20));
        step = setup_value_to_level(rec[-0x12], rec[-0x11], g_gtmain_tune_car_setup_ptr[0x7b], rec[-0x13]) + 1;
        setup_select_items[4].flags &= 0x1f;
    } else {
        step = 0;
    }
    g_gtmain_setup_suspension_rows[4].rear = step;
    return 1;
}
