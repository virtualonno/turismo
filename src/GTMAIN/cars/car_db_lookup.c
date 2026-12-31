#include "tuning/car_setup.h"
#include "physics/engine_curve.h"
#include "gt_crt.h"
#include "parts/part_table.h"
#include "parts/car_parts_cmd.h"
#include "../gtmain_internal.h"
#include "car/car_decls.h"
#include "../gtmain_data_externs.h"


unsigned char *car_code_by_index(int car_idx)
{
    int off = car_idx * 6 + 32;
    return g_gtmain_sysdat_car_codes + off;
}

#define CAR_DB_FIND_ENTRY_FN db_find_entry_by_name
#include "car/car_db_find_entry.inc"
#undef CAR_DB_FIND_ENTRY_FN

/* Finds a car's entry by its code in a database group; a code whose fifth letter is 'r' that is
   not found is retried as 'n' among flagged entries. */

int db_find_car_entry(int name, int db, int group)
{
    int idx;
    char code[8];

    crt_strcpy(code, (const char *)name);
    idx = db_find_entry_by_name(code, (void *)db, group, 0);
    if (idx < 0 && code[4] == 'r') {
        code[4] = 'n';
        idx = db_find_entry_by_name(code, (void *)db, group, 1);
    }
    return idx;
}

/* The index of the car whose code is code, or -1. */

int find_car_index_by_code(int code)
{
    int count;
    int i;

    count = car_count();
    for (i = 0; i < count; i++) {
        if (strcmp((const char *)code, car_code_by_index(i)) == 0) {
            return i;
        }
    }
    return -1;
}

void *copy_car_base_spec(CarSpec *dst, const void *src)
{
    return crt_memcpy(dst, src, sizeof(CarSpec));
}

unsigned int k_gtmain_part_cmd_adjustment[7] = { PART_CMDS_ADJUSTMENT };
unsigned int k_gtmain_part_cmd_brakes[4] = { PART_CMDS_BRAKES };
unsigned int k_gtmain_part_cmd_clutch[7] = { PART_CMDS_CLUTCH };
unsigned int k_gtmain_part_cmd_flywheel[5] = { PART_CMDS_FLYWHEEL };
unsigned int k_gtmain_part_cmd_gearbox[2] = { PART_CMDS_GEARBOX };
unsigned int k_gtmain_part_cmd_lightweight[2] = { PART_CMDS_LIGHTWEIGHT };
unsigned int k_gtmain_part_cmd_driveshaft[4] = { PART_CMDS_DRIVESHAFT };
unsigned int k_gtmain_part_cmd_racing_mod[6] = { PART_CMDS_RACING_MOD };
unsigned int k_gtmain_part_cmd_suspension[11] = { PART_CMDS_SUSPENSION };
unsigned int k_gtmain_part_cmd_tires[5] = { PART_CMDS_TIRES };
static unsigned int k_gtmain_part_cmd_tire_compound[21] = { PART_CMDS_TIRE_COMPOUND };
static unsigned int k_gtmain_part_cmd_tire_load[7] = { PART_CMDS_TIRE_LOAD };

#define TIRE_COMPOUND_COMMANDS k_gtmain_part_cmd_tire_compound
#define TIRE_LOAD_COMMANDS k_gtmain_part_cmd_tire_load
#include "parts/apply_part_commands.inc"
#undef TIRE_COMPOUND_COMMANDS
#undef TIRE_LOAD_COMMANDS
