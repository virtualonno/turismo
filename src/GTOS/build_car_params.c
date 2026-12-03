#include "car_setup.h"
#include "engine_curve.h"
#include "part_table.h"
#include "gt_crt.h"

extern struct PartEntry k_gtos_car_part_apply_table[];
extern unsigned int k_gtos_gear_ratio_part_cmds[];
void *copy_car_row(CarSpec *, const void *);

static void build_car_params(CarSpec *dst, TuneCar *settings, struct DbHdr *db)
{
    struct PartEntry *part = k_gtos_car_part_apply_table;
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
                copy_car_row(dst, data);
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
                apply_part_commands((char *)dst, data, k_gtos_gear_ratio_part_cmds, db);
                goto apply;
            }
        }
        part++;
        selection++;
        type = part->type;
        value = type;
    } while (value != PART_DISPATCH_END);
}

static unsigned int k_gtos_gear_ratio_part_cmds[7] = {
    0x01004578u, 0x01004979u, 0x01004d7au, 0x0100517bu,
    0x0100557cu, 0x0100597du, 0x00000000u,
};

extern unsigned int g_gtos_part_cmd_adjustment[];
static unsigned int g_gtos_part_cmd_1[17] = {
    0x0210013eu, 0x02100540u, 0x02100942u, 0x02100d44u,
    0x02101146u, 0x02101548u, 0x0210194au, 0x02101d4cu,
    0x0210214eu, 0x02102550u, 0x02102952u, 0x02102d54u,
    0x02103156u, 0x02103558u, 0x0210395au, 0x02103d5cu,
    0x00000000u,
};
extern unsigned int g_gtos_part_cmd_2[];
extern unsigned int g_gtos_part_cmd_3[];
extern unsigned int g_gtos_part_cmd_4[];
extern unsigned int g_gtos_part_cmd_5[];
extern unsigned int g_gtos_part_cmd_6[];
extern unsigned int g_gtos_part_cmd_7[];
extern unsigned int g_gtos_part_cmd_8[];
extern unsigned int g_gtos_part_cmd_9[];
extern unsigned int g_gtos_part_cmd_10[];

static struct PartEntry k_gtos_car_part_apply_table[24] = {
    { PART_DISPATCH_BASE_CAR, PART_TABLE_CAR, 0 },
    { PART_DISPATCH_COMMANDS, PART_TABLE_ADJUSTMENT, g_gtos_part_cmd_adjustment },
    { PART_DISPATCH_ENGINE_BALANCE, PART_TABLE_ENGINE_BALANCE, g_gtos_part_cmd_1 },
    { PART_DISPATCH_COMMANDS, PART_TABLE_BRAKES, g_gtos_part_cmd_2 },
    { PART_DISPATCH_BRAKE_CTRL, PART_TABLE_BRAKE_CTRL, 0 },
    { PART_DISPATCH_COMMANDS, PART_TABLE_CLUTCH, g_gtos_part_cmd_3 },
    { PART_DISPATCH_COMMANDS, PART_TABLE_COMPRESSION, g_gtos_part_cmd_1 },
    { PART_DISPATCH_COMMANDS, PART_TABLE_COMPUTER, g_gtos_part_cmd_1 },
    { PART_DISPATCH_COMMANDS, PART_TABLE_DISPLACEMENT, g_gtos_part_cmd_1 },
    { PART_DISPATCH_COMMANDS, PART_TABLE_FLYWHEEL, g_gtos_part_cmd_4 },
    { PART_DISPATCH_GEARBOX, PART_TABLE_GEARBOX, g_gtos_part_cmd_5 },
    { PART_DISPATCH_COMMANDS, PART_TABLE_INTERCOOLER, g_gtos_part_cmd_1 },
    { PART_DISPATCH_COMMANDS, PART_TABLE_WEIGHT_RED, g_gtos_part_cmd_6 },
    { PART_DISPATCH_MUFFLER, PART_TABLE_MUFFLER, g_gtos_part_cmd_1 },
    { PART_DISPATCH_NA_TUNE, PART_TABLE_NA_TUNE, g_gtos_part_cmd_1 },
    { PART_DISPATCH_COMMANDS, PART_TABLE_PORT_POLISH, g_gtos_part_cmd_1 },
    { PART_DISPATCH_COMMANDS, PART_TABLE_DRIVESHAFT, g_gtos_part_cmd_7 },
    { PART_DISPATCH_RACING_MOD, PART_TABLE_RACING_MOD, g_gtos_part_cmd_8 },
    { PART_DISPATCH_STABILIZER_F, PART_TABLE_STABILIZER_F, 0 },
    { PART_DISPATCH_STABILIZER_R, PART_TABLE_STABILIZER_R, 0 },
    { PART_DISPATCH_SUSPENSION, PART_TABLE_SUSPENSION, g_gtos_part_cmd_9 },
    { PART_DISPATCH_COMMANDS, PART_TABLE_TIRES, g_gtos_part_cmd_10 },
    { PART_DISPATCH_TURBO, PART_TABLE_TURBO, g_gtos_part_cmd_1 },
    { PART_DISPATCH_END, 0, 0 },
};
