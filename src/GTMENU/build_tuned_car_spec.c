#include "car_setup.h"
#include "engine_curve.h"
#include "part_table.h"
#include "gt_crt.h"

void *copy_car_spec(CarSpec *, const void *);

static unsigned int k_gtmenu_partcmd_adjustment[7] = { 0x01000057, 0x01000488, 0x01000889, 0x01500c45, 0x01003d18, 0x0100407c, 0x00000000 };
static unsigned int k_gtmenu_partcmd_brakes[4] = { 0x01000060, 0x01000461, 0x01000863, 0x00000000 };
static unsigned int k_gtmenu_partcmd_clutch[7] = { 0x0200002b, 0x0200042c, 0x02000864, 0x02000c65, 0x01001033, 0x0100148b, 0x00000000 };
static unsigned int k_gtmenu_partcmd_flywheel[5] = { 0x0200002b, 0x0200042c, 0x02000864, 0x02000c65, 0x00000000 };
static unsigned int k_gtmenu_partcmd_gearkit[2] = { 0x0100002a, 0x00000000 };
static unsigned int k_gtmenu_partcmd_weight_red[2] = { 0x0210005a, 0x00000000 };
static unsigned int k_gtmenu_partcmd_propshaft[4] = { 0x0200002c, 0x02000464, 0x02000865, 0x00000000 };
static unsigned int k_gtmenu_partcmd_racemod[6] = { 0x01100014, 0x01100816, 0x0110100c, 0x02101c5a, 0x01001862, 0x00000000 };
static unsigned int k_gtmenu_partcmd_suspension[11] = { 0x01000072, 0x01000476, 0x01000874, 0x01000c78, 0x01001070, 0x0100147e, 0x01001882, 0x01001c80, 0x01002084, 0x0100247c, 0x00000000 };
static unsigned int k_gtmenu_partcmd_tires[5] = { 0x01900086, 0x01900087, 0x01a0086a, 0x01a0086b, 0x00000000 };
unsigned int k_gtmenu_partcmd_tire_grip[21] = {
    16777356, 16778374, 20973850, 20983084, 24137870, 25203888, 25223363, 23145724, 20013406,
    20019556, 16879757, 16880775, 21076259, 21085493, 24240287, 25306326, 25325801, 23248137,
    20115818, 20121968, 0,
};
unsigned int k_gtmenu_partcmd_tire_tread[7] = { 16777322, 16778342, 16779368, 16780395, 16781415, 16782441, 0 };
static unsigned int k_gtmenu_partcmd_turbine[7] = {
    0x01004578u, 0x01004979u, 0x01004d7au, 0x0100517bu,
    0x0100557cu, 0x0100597du, 0x00000000u,
};
static unsigned int k_gtmenu_partcmd_torque_curve[17] = {
    0x0210013eu, 0x02100540u, 0x02100942u, 0x02100d44u,
    0x02101146u, 0x02101548u, 0x0210194au, 0x02101d4cu,
    0x0210214eu, 0x02102550u, 0x02102952u, 0x02102d54u,
    0x02103156u, 0x02103558u, 0x0210395au, 0x02103d5cu,
    0x00000000u,
};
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
asm("\t.globl\tk_gtmenu_part_carid_off_biased\nk_gtmenu_part_carid_off_biased = k_gtmenu_part_dispatch_table + 0xb1\n");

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
asm("\t.rdata\n\t.align\t2\n\t.word\t0\n\t.text\n");
