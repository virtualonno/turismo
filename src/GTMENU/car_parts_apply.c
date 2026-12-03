#include "car_setup.h"
#include "engine_curve.h"
#include "gt_crt.h"
#include "part_table.h"

/* Copies a whole car spec record; build_tuned_car_spec uses it for a part that replaces the spec. */

void *copy_car_spec(CarSpec *dst, const void *src)
{
    return crt_memcpy(dst, src, sizeof(CarSpec));
}

extern unsigned int k_gtmenu_partcmd_tire_grip[];
extern unsigned int k_gtmenu_partcmd_tire_tread[];

enum {
    GTMENU_PART_CMD_COPY_U8 = 0,
    GTMENU_PART_CMD_COPY_U16 = 1,
    GTMENU_PART_CMD_COPY_U32 = 2,
    GTMENU_PART_CMD_COPY_6B = 3,
    GTMENU_PART_CMD_COPY_NOP = 4,
    GTMENU_PART_CMD_COPY_12B = 5,
    GTMENU_PART_CMD_COPY_13B = 6,
    GTMENU_PART_CMD_COPY_17B = 7,
    GTMENU_PART_CMD_COPY_19B = 8,
    GTMENU_PART_CMD_TIRE_COMPOUND = 9,
    GTMENU_PART_CMD_TIRE_LOAD = 10
};

void apply_part_commands(char *dst_base, char *src_base, unsigned int *cmds, struct DbHdr *db_hdr)
{
    while (*cmds != 0) {
        unsigned int cmd = *cmds;
        char *dst = dst_base + (cmd & 0x3ff);
        char *src = src_base + ((cmd >> 10) & 0x3ff);
        if ((cmd >> 24) == 1) {
            int len;
            switch ((cmd >> 20) & 0xf) {
            case GTMENU_PART_CMD_COPY_U8:
                *dst = *src;
                len = 1;
                break;
            case GTMENU_PART_CMD_COPY_U16:
                *(unsigned short *)dst = *(unsigned short *)src;
                len = 2;
                break;
            case GTMENU_PART_CMD_COPY_U32:
                *(unsigned int *)dst = *(unsigned int *)src;
                len = 4;
                break;
            case GTMENU_PART_CMD_COPY_6B:
                len = 6;
                break;
            case GTMENU_PART_CMD_COPY_12B:
                len = 12;
                break;
            case GTMENU_PART_CMD_COPY_13B:
                len = 13;
                break;
            case GTMENU_PART_CMD_COPY_17B:
                len = 17;
                break;
            case GTMENU_PART_CMD_COPY_19B:
                len = 19;
                break;
            case GTMENU_PART_CMD_TIRE_COMPOUND:
            {
                int idx;
                unsigned int *sub;
                sub = k_gtmenu_partcmd_tire_grip;
                idx = 36;
                goto do_sub;
            case GTMENU_PART_CMD_TIRE_LOAD:
                idx = 37;
                sub = k_gtmenu_partcmd_tire_tread;
            do_sub:
                {
                    struct Tab *tab = (struct Tab *)((char *)db_hdr + db_hdr->ents[idx].off);
                    int stride = tab->stride;
                    apply_part_commands(dst_base, tab->data + (*(short *)src - 1) * stride, sub, db_hdr);
                }
            }
            case GTMENU_PART_CMD_COPY_NOP:
            default:
                len = 0;
                break;
            }
            if (len >= 5) {
                crt_memcpy(dst, src, len);
            }
        } else {
            unsigned int mult = *(unsigned char *)src;
            if (((cmd >> 20) & 0xf) == GTMENU_PART_CMD_COPY_U8) {
                *(unsigned char *)dst = (unsigned int)(*(unsigned char *)dst * mult) / 100;
            } else {
                *(unsigned short *)dst = (unsigned int)(*(unsigned short *)dst * mult) / 100;
            }
        }
        cmds++;
    }
}
asm("\t.rdata\n\t.align\t2\n\t.word\t0\n\t.text\n");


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

static int scale_setting_step(int min_val, int max_val, int value, int steps)
{
    max_val -= min_val;
    value -= min_val;
    if (max_val == 0) {
        return 0;
    }
    value = (value * (steps - 1)) / max_val;
    if (value < 0) {
        value = 0;
    }
    if (value >= steps) {
        value = steps - 1;
    }
    return value;
}

/* Copies a fitted part's setting values from its table row into a car's settings,
   with the step each value takes between the row's lower and upper bounds. */
void set_part_settings(TuneCar *settings, int table, void *data)
{
    switch (table) {
    case PART_TABLE_BRAKE_CTRL:
        {
            BrakePart *part = (BrakePart *)data;
            settings->brake_f = part->brake_f;
            settings->brake_f_level = scale_setting_step(part->brake_f_range.min, part->brake_f_range.max, part->brake_f, part->brake_f_levels);
            settings->brake_r = part->brake_r;
            settings->brake_r_level = scale_setting_step(part->brake_r_range.min, part->brake_r_range.max, part->brake_r, part->brake_r_levels);
        }
        break;
    case PART_TABLE_GEARBOX:
        {
            GearPart *part = (GearPart *)data;
            crt_memcpy(settings->gear_ratio, part->gear_ratio, sizeof(settings->gear_ratio));
        }
        break;
    case PART_TABLE_RACING_MOD:
        {
            AeroPart *part = (AeroPart *)data;
            settings->downforce_f = part->downforce_f;
            settings->downforce_r = part->downforce_r;
        }
        break;
    case PART_TABLE_STABILIZER_F:
        {
            StabilizerPart *part = (StabilizerPart *)data;
            settings->stabilizer_f = part->stabilizer;
            settings->stabilizer_f_level = scale_setting_step(part->range.min, part->range.max, part->stabilizer, part->levels);
        }
        break;
    case PART_TABLE_STABILIZER_R:
        {
            StabilizerPart *part = (StabilizerPart *)data;
            settings->stabilizer_r = part->stabilizer;
            settings->stabilizer_r_level = scale_setting_step(part->range.min, part->range.max, part->stabilizer, part->levels);
        }
        break;
    case PART_TABLE_SUSPENSION:
        {
            SuspensionPart *part = (SuspensionPart *)data;
            settings->ride_height_f = part->ride_height_f;
            settings->spring_f = part->spring_f;
            settings->camber_f = part->camber_f;
            settings->damper_f.f1_bump = part->damper_f.f1_bump;
            settings->damper_f.f1_rev = part->damper_f.f1_rev;
            settings->damper_f.f2_bump = part->damper_f.f2_bump;
            settings->damper_f.f2_rev = part->damper_f.f2_rev;
            settings->damper_f_level = scale_setting_step(part->damper_f_range[0].min, part->damper_f_range[0].max, part->damper_f.f1_bump, part->damper_f_levels);
            settings->ride_height_r = part->ride_height_r;
            settings->spring_r = part->spring_r;
            settings->camber_r = part->camber_r;
            settings->damper_r.f1_bump = part->damper_r.f1_bump;
            settings->damper_r.f1_rev = part->damper_r.f1_rev;
            settings->damper_r.f2_bump = part->damper_r.f2_bump;
            settings->damper_r.f2_rev = part->damper_r.f2_rev;
            settings->damper_r_level = scale_setting_step(part->damper_r_range[0].min, part->damper_r_range[0].max, part->damper_r.f1_bump, part->damper_r_levels);
        }
        break;
    case PART_TABLE_TURBO:
        {
            TurboPart *part = (TurboPart *)data;
            settings->wastegate = part->wastegate;
        }
        break;
    }
}
