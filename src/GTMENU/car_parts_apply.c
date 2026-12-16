#include "car_setup.h"
#include "engine_curve.h"
#include "gt_crt.h"
#include "part_table.h"
#include "car_parts_cmd.h"
#include "car_parts_apply.h"

/* Copies a whole car spec record; build_tuned_car_spec uses it for a part that replaces the spec. */

static void *copy_car_spec(CarSpec *dst, const void *src)
{
    return crt_memcpy(dst, src, sizeof(CarSpec));
}

extern unsigned int k_gtmenu_partcmd_tire_grip[21];
extern unsigned int k_gtmenu_partcmd_tire_tread[7];

#define TIRE_COMPOUND_COMMANDS k_gtmenu_partcmd_tire_grip
#define TIRE_LOAD_COMMANDS k_gtmenu_partcmd_tire_tread
#include "apply_part_commands.inc"
#undef TIRE_COMPOUND_COMMANDS
#undef TIRE_LOAD_COMMANDS


static unsigned int k_gtmenu_partcmd_adjustment[7] = { PART_CMDS_ADJUSTMENT };
static unsigned int k_gtmenu_partcmd_brakes[4] = { PART_CMDS_BRAKES };
static unsigned int k_gtmenu_partcmd_clutch[7] = { PART_CMDS_CLUTCH };
static unsigned int k_gtmenu_partcmd_flywheel[5] = { PART_CMDS_FLYWHEEL };
static unsigned int k_gtmenu_partcmd_gearkit[2] = { PART_CMDS_GEARBOX };
static unsigned int k_gtmenu_partcmd_weight_red[2] = { PART_CMDS_LIGHTWEIGHT };
static unsigned int k_gtmenu_partcmd_propshaft[4] = { PART_CMDS_DRIVESHAFT };
static unsigned int k_gtmenu_partcmd_racemod[6] = { PART_CMDS_RACING_MOD };
static unsigned int k_gtmenu_partcmd_suspension[11] = { PART_CMDS_SUSPENSION };
static unsigned int k_gtmenu_partcmd_tires[5] = { PART_CMDS_TIRES };
unsigned int k_gtmenu_partcmd_tire_grip[21] = { PART_CMDS_TIRE_COMPOUND };
unsigned int k_gtmenu_partcmd_tire_tread[7] = { PART_CMDS_TIRE_LOAD };
static unsigned int k_gtmenu_partcmd_turbine[7] = { PART_CMDS_TURBO_BOOST };
static unsigned int k_gtmenu_partcmd_torque_curve[17] = { PART_CMDS_TORQUE_CURVE };
static struct PartEntry k_gtmenu_part_dispatch_table[24] = {
    { PART_DISPATCH_BASE_CAR, PART_TABLE_CAR, 0 },
    { PART_DISPATCH_COMMANDS, PART_TABLE_ADJUSTMENT, k_gtmenu_partcmd_adjustment },
    { PART_DISPATCH_ENGINE_BALANCE, PART_TABLE_ENGINE_BALANCE, k_gtmenu_partcmd_torque_curve },
    { PART_DISPATCH_COMMANDS, PART_TABLE_BRAKES, k_gtmenu_partcmd_brakes },
    { PART_DISPATCH_BRAKE_CTRL, PART_TABLE_BRAKE_CTRL, 0 },
    { PART_DISPATCH_COMMANDS, PART_TABLE_CLUTCH, k_gtmenu_partcmd_clutch },
    { PART_DISPATCH_COMMANDS, PART_TABLE_COMPRESSION, k_gtmenu_partcmd_torque_curve },
    { PART_DISPATCH_COMMANDS, PART_TABLE_COMPUTER, k_gtmenu_partcmd_torque_curve },
    { PART_DISPATCH_COMMANDS, PART_TABLE_DISPLACEMENT, k_gtmenu_partcmd_torque_curve },
    { PART_DISPATCH_COMMANDS, PART_TABLE_FLYWHEEL, k_gtmenu_partcmd_flywheel },
    { PART_DISPATCH_GEARBOX, PART_TABLE_GEARBOX, k_gtmenu_partcmd_gearkit },
    { PART_DISPATCH_COMMANDS, PART_TABLE_INTERCOOLER, k_gtmenu_partcmd_torque_curve },
    { PART_DISPATCH_COMMANDS, PART_TABLE_WEIGHT_RED, k_gtmenu_partcmd_weight_red },
    { PART_DISPATCH_MUFFLER, PART_TABLE_MUFFLER, k_gtmenu_partcmd_torque_curve },
    { PART_DISPATCH_NA_TUNE, PART_TABLE_NA_TUNE, k_gtmenu_partcmd_torque_curve },
    { PART_DISPATCH_COMMANDS, PART_TABLE_PORT_POLISH, k_gtmenu_partcmd_torque_curve },
    { PART_DISPATCH_COMMANDS, PART_TABLE_DRIVESHAFT, k_gtmenu_partcmd_propshaft },
    { PART_DISPATCH_RACING_MOD, PART_TABLE_RACING_MOD, k_gtmenu_partcmd_racemod },
    { PART_DISPATCH_STABILIZER_F, PART_TABLE_STABILIZER_F, 0 },
    { PART_DISPATCH_STABILIZER_R, PART_TABLE_STABILIZER_R, 0 },
    { PART_DISPATCH_SUSPENSION, PART_TABLE_SUSPENSION, k_gtmenu_partcmd_suspension },
    { PART_DISPATCH_COMMANDS, PART_TABLE_TIRES, k_gtmenu_partcmd_tires },
    { PART_DISPATCH_TURBO, PART_TABLE_TURBO, k_gtmenu_partcmd_torque_curve },
    { PART_DISPATCH_END, 0, 0 },
};

void build_tuned_car_spec(CarSpec *dst, TuneCar *settings, struct DbHdr *db)
{
    struct PartEntry *part = k_gtmenu_part_dispatch_table;
    unsigned short *selection = (unsigned short *)settings;

    short type;
    int value;
    int first = (unsigned short)part->type;

    type = first;
    if (first == PART_DISPATCH_END)
        return;
    do {
        int id = *selection;
        if (id != 0) {
            struct Tab *table;
            char *data;
            value = type;
            if (value == PART_DISPATCH_BASE_CAR) {
                id &= 0xfff;
            }
            table = (struct Tab *)((char *)db + db->ents[part->table].off);
            data = table->data + (id - 1) * table->stride;
            switch (value) {
            case PART_DISPATCH_END:
                return;
            case PART_DISPATCH_BASE_CAR:
                copy_car_spec(dst, data);
                break;
            case PART_DISPATCH_COMMANDS:
            apply:
                apply_part_commands((char *)dst, data, part->commands, db);
                break;
            case PART_DISPATCH_ENGINE_BALANCE:
            case PART_DISPATCH_NA_TUNE:
                {
                    int i;
                    value = ((EngineRpmPart *)data)->rpm_delta;
                    for (i = 0; i < 16; i++) {
                        dst->curve_rpm[i] += value;
                    }
                    dst->max_rpm += value;
                    dst->shift_rpm_hi += value;
                }
                goto apply;
            case PART_DISPATCH_BRAKE_CTRL:
                dst->brake_f = settings->brake_f;
                dst->brake_r = settings->brake_r;
                break;
            case PART_DISPATCH_GEARBOX:
                crt_memcpy(dst->gear_ratios, settings->gear_ratio, sizeof(dst->gear_ratios));
                goto apply;
            case PART_DISPATCH_MUFFLER:
                dst->exhaust_bank_id = ((MufflerPart *)data)->exhaust_bank_id;
                goto apply;
            case PART_DISPATCH_RACING_MOD:
                dst->downforce_f = settings->downforce_f;
                dst->downforce_r = settings->downforce_r;
                goto apply;
            case PART_DISPATCH_STABILIZER_F:
                dst->stabilizer_f = settings->stabilizer_f;
                break;
            case PART_DISPATCH_STABILIZER_R:
                dst->stabilizer_r = settings->stabilizer_r;
                break;
            case PART_DISPATCH_SUSPENSION:
                dst->ride_height_f = settings->ride_height_f;
                dst->camber_f = settings->camber_f;
                dst->spring_f = settings->spring_f;
                dst->damper_f_f1_bump = settings->damper_f.f1_bump;
                dst->damper_f_f1_rev = settings->damper_f.f1_rev;
                dst->damper_f_f2_bump = settings->damper_f.f2_bump;
                dst->damper_f_f2_rev = settings->damper_f.f2_rev;
                dst->ride_height_r = settings->ride_height_r;
                dst->camber_r = settings->camber_r;
                dst->spring_r = settings->spring_r;
                dst->damper_r_f1_bump = settings->damper_r.f1_bump;
                dst->damper_r_f1_rev = settings->damper_r.f1_rev;
                dst->damper_r_f2_bump = settings->damper_r.f2_bump;
                dst->damper_r_f2_rev = settings->damper_r.f2_rev;
                goto apply;
            case PART_DISPATCH_TURBO:
                dst->boost_limit = settings->wastegate;
                apply_part_commands((char *)dst, data, k_gtmenu_partcmd_turbine, db);
                goto apply;
            }
        }
        part++;
        selection++;
        type = part->type;
        value = type;
    } while (value != PART_DISPATCH_END);
}

#include "set_part_settings.inc"
