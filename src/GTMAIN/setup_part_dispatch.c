#include <stdio.h>
#include "gtmain_internal.h"

struct SetupPartSyncEntry {
    short part_id;
    short pad;
    void *load;
    void *apply;
};

#if defined(VERSION_US) || defined(VERSION_EU)
extern int setup_load_front_stabilizer_west(void);
#else
extern int setup_load_front_stabilizer(void);
#endif
struct SetupPartSyncEntry k_gtmain_setup_part_sync_table[8] = {
    { 33, 0, (void *)&setup_load_suspension, (void *)&setup_apply_suspension },
#if defined(VERSION_US) || defined(VERSION_EU)
    { 31, 0, (void *)&setup_load_front_stabilizer_west, (void *)&setup_apply_front_stabilizer },
    { 32, 0, (void *)&setup_load_rear_stabilizer, (void *)&setup_apply_rear_stabilizer },
#else
    { 31, 0, (void *)&setup_load_front_stabilizer, (void *)&setup_apply_front_stabilizer },
    { 32, 0, (void *)&setup_load_rear_stabilizer, (void *)&setup_apply_rear_stabilizer },
#endif
    { 17, 0, (void *)&setup_load_brake, (void *)&setup_apply_brake },
    { 35, 0, (void *)&setup_load_turbo, (void *)&setup_apply_turbo },
    { 23, 0, (void *)&setup_load_gear_ratios, (void *)&setup_apply_gear_ratios },
    { 30, 0, (void *)&setup_load_aero, (void *)&setup_apply_aero },
    { -1, 0, (void *)&setup_load_aero, (void *)&setup_apply_aero },
};

void setup_load_all_pages(void)
{
    struct SetupPartSyncEntry *p = k_gtmain_setup_part_sync_table;
    for (;;) {
        int id = p->part_id;
        if (id < 0) {
            break;
        }
        g_gtmain_tune_active_part_id = id;
        setup_invoke_handler((void (*)(void))p->load);
        p++;
    }
}

void setup_apply_part_defaults(int part_id)
{
    struct SetupPartSyncEntry *p = k_gtmain_setup_part_sync_table;
    for (;;) {
        int id = p->part_id;
        if (id < 0) {
            break;
        }
        g_gtmain_tune_active_part_id = part_id;
        if (part_id == id) {
            setup_invoke_handler((void (*)(void))p->apply);
        }
        p++;
    }
    printf("status change ok.\n\n");
}
