#include "car_setup.h"
#include "engine_curve.h"
#include "part_table.h"
#include "gt_crt.h"

void *copy_car_base_spec(CarSpec *dst, const void *src);

extern unsigned int k_gtmain_part_cmd_adjustment[7];
extern unsigned int k_gtmain_part_cmd_brakes[4];
extern unsigned int k_gtmain_part_cmd_clutch[7];
extern unsigned int k_gtmain_part_cmd_flywheel[5];
extern unsigned int k_gtmain_part_cmd_gearbox[2];
extern unsigned int k_gtmain_part_cmd_lightweight[2];
extern unsigned int k_gtmain_part_cmd_driveshaft[4];
extern unsigned int k_gtmain_part_cmd_racing_mod[6];
extern unsigned int k_gtmain_part_cmd_suspension[11];
extern unsigned int k_gtmain_part_cmd_tires[5];

/* Turbo boost table copies 6 u8 boost-curve fields from part-row bytes 17..22
 * into CarSpec bytes 0x178..0x17d (offsets 0x178..0x17d). */
static unsigned int k_gtmain_part_cmd_turbo_boost[7] = {
    PART_CMD_COPY(PART_COPY_U8, 17, 0x178),
    PART_CMD_COPY(PART_COPY_U8, 18, 0x179),
    PART_CMD_COPY(PART_COPY_U8, 19, 0x17a),
    PART_CMD_COPY(PART_COPY_U8, 20, 0x17b),
    PART_CMD_COPY(PART_COPY_U8, 21, 0x17c),
    PART_CMD_COPY(PART_COPY_U8, 22, 0x17d),
    PART_CMD_END,
};

/* Torque-curve scaling table multiplies the 16 u16 CarSpec torque bins at
 * offsets 0x13e..0x15c by the part row's 16 u8 percentage multipliers (bytes 0..15). */
static unsigned int k_gtmain_part_cmd_torque_curve[17] = {
    PART_CMD_SCALE_U16(0,  0x13e), PART_CMD_SCALE_U16(1,  0x140),
    PART_CMD_SCALE_U16(2,  0x142), PART_CMD_SCALE_U16(3,  0x144),
    PART_CMD_SCALE_U16(4,  0x146), PART_CMD_SCALE_U16(5,  0x148),
    PART_CMD_SCALE_U16(6,  0x14a), PART_CMD_SCALE_U16(7,  0x14c),
    PART_CMD_SCALE_U16(8,  0x14e), PART_CMD_SCALE_U16(9,  0x150),
    PART_CMD_SCALE_U16(10, 0x152), PART_CMD_SCALE_U16(11, 0x154),
    PART_CMD_SCALE_U16(12, 0x156), PART_CMD_SCALE_U16(13, 0x158),
    PART_CMD_SCALE_U16(14, 0x15a), PART_CMD_SCALE_U16(15, 0x15c),
    PART_CMD_END,
};

static struct PartEntry k_gtmain_part_dispatch_table[24] = {
    { PART_DISPATCH_BASE_CAR, PART_TABLE_CAR, 0 },
    { PART_DISPATCH_COMMANDS, PART_TABLE_ADJUSTMENT, k_gtmain_part_cmd_adjustment },
    { PART_DISPATCH_ENGINE_BALANCE, PART_TABLE_ENGINE_BALANCE, k_gtmain_part_cmd_torque_curve },
    { PART_DISPATCH_COMMANDS, PART_TABLE_BRAKES, k_gtmain_part_cmd_brakes },
    { PART_DISPATCH_BRAKE_CTRL, PART_TABLE_BRAKE_CTRL, 0 },
    { PART_DISPATCH_COMMANDS, PART_TABLE_CLUTCH, k_gtmain_part_cmd_clutch },
    { PART_DISPATCH_COMMANDS, PART_TABLE_COMPRESSION, k_gtmain_part_cmd_torque_curve },
    { PART_DISPATCH_COMMANDS, PART_TABLE_COMPUTER, k_gtmain_part_cmd_torque_curve },
    { PART_DISPATCH_COMMANDS, PART_TABLE_DISPLACEMENT, k_gtmain_part_cmd_torque_curve },
    { PART_DISPATCH_COMMANDS, PART_TABLE_FLYWHEEL, k_gtmain_part_cmd_flywheel },
    { PART_DISPATCH_GEARBOX, PART_TABLE_GEARBOX, k_gtmain_part_cmd_gearbox },
    { PART_DISPATCH_COMMANDS, PART_TABLE_INTERCOOLER, k_gtmain_part_cmd_torque_curve },
    { PART_DISPATCH_COMMANDS, PART_TABLE_WEIGHT_RED, k_gtmain_part_cmd_lightweight },
    { PART_DISPATCH_MUFFLER, PART_TABLE_MUFFLER, k_gtmain_part_cmd_torque_curve },
    { PART_DISPATCH_NA_TUNE, PART_TABLE_NA_TUNE, k_gtmain_part_cmd_torque_curve },
    { PART_DISPATCH_COMMANDS, PART_TABLE_PORT_POLISH, k_gtmain_part_cmd_torque_curve },
    { PART_DISPATCH_COMMANDS, PART_TABLE_DRIVESHAFT, k_gtmain_part_cmd_driveshaft },
    { PART_DISPATCH_RACING_MOD, PART_TABLE_RACING_MOD, k_gtmain_part_cmd_racing_mod },
    { PART_DISPATCH_STABILIZER_F, PART_TABLE_STABILIZER_F, 0 },
    { PART_DISPATCH_STABILIZER_R, PART_TABLE_STABILIZER_R, 0 },
    { PART_DISPATCH_SUSPENSION, PART_TABLE_SUSPENSION, k_gtmain_part_cmd_suspension },
    { PART_DISPATCH_COMMANDS, PART_TABLE_TIRES, k_gtmain_part_cmd_tires },
    { PART_DISPATCH_TURBO, PART_TABLE_TURBO, k_gtmain_part_cmd_torque_curve },
    { PART_DISPATCH_END, 0, 0 },
};

void build_car_spec_from_parts(CarSpec *dst, TuneCar *settings, struct DbHdr *db)
{
    struct PartEntry *part = k_gtmain_part_dispatch_table;
    /* Walks the 23 contiguous u_short selection slots at the head of TuneCar:
     * slot 0 = car_id, slot 1 = adjustment, slots 2..22 = parts[0..20]. */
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
                copy_car_base_spec(dst, data);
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
                apply_part_commands((char *)dst, data, k_gtmain_part_cmd_turbo_boost, db);
                goto apply;
            }
        }
        part++;
        selection++;
        type = part->type;
        value = type;
    } while (value != PART_DISPATCH_END);
}
