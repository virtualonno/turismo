#include "car_setup.h"
#include "engine_curve.h"
#include "gt_crt.h"
#include "part_table.h"
#include "video_mode_info.h"
#include "gtos_internal.h"

/* Copies a car's database row into its parameter block. */

void *copy_car_row(CarSpec *car, const void *row)
{
    return crt_memcpy(car, row, sizeof(CarSpec));
}

/* Part command lists: copies or percentage-scales database fields into a car parameter block
   (bits 0-9 dst, 10-19 src, 20-23 width, 24-31 op: 1 copies, others scale). */

enum {
    PART_CMD_COPY_U8 = 0,
    PART_CMD_COPY_U16 = 1,
    PART_CMD_COPY_U32 = 2,
    PART_CMD_COPY_6B = 3,
    PART_CMD_NOP = 4,
    PART_CMD_COPY_12B = 5,
    PART_CMD_COPY_13B = 6,
    PART_CMD_COPY_17B = 7,
    PART_CMD_COPY_19B = 8,
    PART_CMD_SUBTABLE_36 = 9,
    PART_CMD_SUBTABLE_37 = 10
};

static unsigned int part_cmd_tbl36[];
static unsigned int part_cmd_tbl37[];

void apply_part_commands(char *car, char *row, unsigned int *cmds, struct DbHdr *db)
{
    while (*cmds != 0) {
        unsigned int cmd = *cmds;
        char *dst = car + (cmd & 0x3ff);
        char *src = row + ((cmd >> 10) & 0x3ff);
        if ((cmd >> 24) == 1) {
            int len;
            switch ((cmd >> 20) & 0xf) {
            case PART_CMD_COPY_U8:
                *dst = *src;
                len = 1;
                break;
            case PART_CMD_COPY_U16:
                *(unsigned short *)dst = *(unsigned short *)src;
                len = 2;
                break;
            case PART_CMD_COPY_U32:
                *(unsigned int *)dst = *(unsigned int *)src;
                len = 4;
                break;
            case PART_CMD_COPY_6B:
                len = 6;
                break;
            case PART_CMD_COPY_12B:
                len = 12;
                break;
            case PART_CMD_COPY_13B:
                len = 13;
                break;
            case PART_CMD_COPY_17B:
                len = 17;
                break;
            case PART_CMD_COPY_19B:
                len = 19;
                break;
            case PART_CMD_SUBTABLE_36:
            {
                int idx;
                unsigned int *sub;
                sub = part_cmd_tbl36;
                idx = 36;
                goto do_sub;
            case PART_CMD_SUBTABLE_37:
                idx = 37;
                sub = part_cmd_tbl37;
            do_sub:
                {
                    struct Tab *tab = (struct Tab *)((char *)db + db->ents[idx].off);
                    int stride = tab->stride;
                    apply_part_commands(car, tab->data + (*(short *)src - 1) * stride, sub, db);
                }
            }
            case PART_CMD_NOP:
            default:
                len = 0;
                break;
            }
            if (len >= 5) {
                crt_memcpy(dst, src, len);
            }
        } else {
            unsigned int mult = *(unsigned char *)src;
            if (((cmd >> 20) & 0xf) == PART_CMD_COPY_U8) {
                *(unsigned char *)dst = (unsigned int)(*(unsigned char *)dst * mult) / 100;
            } else {
                *(unsigned short *)dst = (unsigned int)(*(unsigned short *)dst * mult) / 100;
            }
        }
        cmds++;
    }
}

unsigned int g_gtos_part_cmd_adjustment[7] = { 0x01000057u, 0x01000488u, 0x01000889u, 0x01500c45u, 0x01003d18u, 0x0100407cu, 0x00000000u };
unsigned int g_gtos_part_cmd_2[4] = { 0x01000060u, 0x01000461u, 0x01000863u, 0x00000000u };
unsigned int g_gtos_part_cmd_3[7] = { 0x0200002bu, 0x0200042cu, 0x02000864u, 0x02000c65u, 0x01001033u, 0x0100148bu, 0x00000000u };
unsigned int g_gtos_part_cmd_4[5] = { 0x0200002bu, 0x0200042cu, 0x02000864u, 0x02000c65u, 0x00000000u };
unsigned int g_gtos_part_cmd_5[2] = { 0x0100002au, 0x00000000u };
unsigned int g_gtos_part_cmd_6[2] = { 0x0210005au, 0x00000000u };
unsigned int g_gtos_part_cmd_7[4] = { 0x0200002cu, 0x02000464u, 0x02000865u, 0x00000000u };
unsigned int g_gtos_part_cmd_8[6] = { 0x01100014u, 0x01100816u, 0x0110100cu, 0x02101c5au, 0x01001862u, 0x00000000u };
unsigned int g_gtos_part_cmd_9[11] = { 0x01000072u, 0x01000476u, 0x01000874u, 0x01000c78u, 0x01001070u, 0x0100147eu, 0x01001882u, 0x01001c80u, 0x01002084u, 0x0100247cu, 0x00000000u };
unsigned int g_gtos_part_cmd_10[5] = { 0x01900086u, 0x01900087u, 0x01a0086au, 0x01a0086bu, 0x00000000u };

static unsigned int part_cmd_tbl36[21] = {
    0x0100008cu, 0x01000486u, 0x0140091au, 0x01402d2cu, 0x0170508eu, 0x018094b0u, 0x0180e0c3u, 0x01612cfcu, 0x0131615eu, 0x01317964u, 0x0101908du, 0x01019487u, 0x01419923u, 0x0141bd35u, 0x0171e09fu, 0x018224d6u, 0x018270e9u, 0x0162bd09u, 0x0132f16au, 0x01330970u, 0x00000000u,
};

static unsigned int part_cmd_tbl37[7] = {
    0x0100006au, 0x01000466u, 0x01000868u, 0x01000c6bu, 0x01001067u, 0x01001469u, 0x00000000u,
};

static struct PartEntry k_gtos_car_part_apply_table[];
static unsigned int k_gtos_gear_ratio_part_cmds[];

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

static unsigned int g_gtos_part_cmd_1[17] = {
    0x0210013eu, 0x02100540u, 0x02100942u, 0x02100d44u,
    0x02101146u, 0x02101548u, 0x0210194au, 0x02101d4cu,
    0x0210214eu, 0x02102550u, 0x02102952u, 0x02102d54u,
    0x02103156u, 0x02103558u, 0x0210395au, 0x02103d5cu,
    0x00000000u,
};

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

/* Fitted parts' settings: the values a part row gives a car, with the step each
   takes between the row's bounds. */

static int value_step(int min_val, int max_val, int value, int steps)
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
            settings->brake_f_level = value_step(part->brake_f_range.min, part->brake_f_range.max, part->brake_f, part->brake_f_levels);
            settings->brake_r = part->brake_r;
            settings->brake_r_level = value_step(part->brake_r_range.min, part->brake_r_range.max, part->brake_r, part->brake_r_levels);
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
            settings->stabilizer_f_level = value_step(part->range.min, part->range.max, part->stabilizer, part->levels);
        }
        break;
    case PART_TABLE_STABILIZER_R:
        {
            StabilizerPart *part = (StabilizerPart *)data;
            settings->stabilizer_r = part->stabilizer;
            settings->stabilizer_r_level = value_step(part->range.min, part->range.max, part->stabilizer, part->levels);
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
            settings->damper_f_level = value_step(part->damper_f_range[0].min, part->damper_f_range[0].max, part->damper_f.f1_bump, part->damper_f_levels);
            settings->ride_height_r = part->ride_height_r;
            settings->spring_r = part->spring_r;
            settings->camber_r = part->camber_r;
            settings->damper_r.f1_bump = part->damper_r.f1_bump;
            settings->damper_r.f1_rev = part->damper_r.f1_rev;
            settings->damper_r.f2_bump = part->damper_r.f2_bump;
            settings->damper_r.f2_rev = part->damper_r.f2_rev;
            settings->damper_r_level = value_step(part->damper_r_range[0].min, part->damper_r_range[0].max, part->damper_r.f1_bump, part->damper_r_levels);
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

/* Row lookup in the car and part database. */

char *table_row(int table, int id, struct DbHdr *db)
{
    struct Tab *tab = (struct Tab *)((char *)db + db->ents[table].off);
    return tab->data + (id - 1) * tab->stride;
}

/* Whether a part's database row names the given car. */

static unsigned char part_car_offset[24];

int gtmain_part_fits_car(int car, int category, int part, struct DbHdr *data)
{
    int id;

    id = *(short *)(table_row(category, part, data) + part_car_offset[category - 15]);
    return (unsigned char)((car ^ id) == 0);
}

/* Byte offset of the car id in each category's part row, from category 15. */
static unsigned char part_car_offset[24] = {
    0x10, 0x04, 0x0a, 0x06, 0x10, 0x10, 0x10, 0x04, 0x32, 0x10, 0x02, 0x10,
    0x10, 0x10, 0x04, 0x0e, 0x04, 0x04, 0x36, 0x04, 0x1a, 0x00, 0x00, 0x00,
};

/* Car parts: the type byte of a part's record. */
static unsigned char k_gtos_part_type_byte_offsets[24];

int part_stage(int category, int part, char *data)
{
    return *(table_row(category, part, data) + k_gtos_part_type_byte_offsets[category - 15]);
}

static unsigned char k_gtos_part_type_byte_offsets[24] = {
    0x00, 0x03, 0x08, 0x08, 0x00, 0x12, 0x00, 0x06, 0x01, 0x12, 0x01, 0x12,
    0x13, 0x00, 0x06, 0x00, 0x06, 0x06, 0x38, 0x06, 0x2b, 0x00, 0x00, 0x00,
};

/* Car parts: a field of a part's record at a per-category offset; nothing calls it. */
extern unsigned char k_gtos_part_field_offset_table[];

static char *part_get_field_ptr(int category, int part, char *data)
{
    return table_row(category, part, data) + k_gtos_part_field_offset_table[category - 15];
}

/* Car parts: the owned-part bitmap of a category, and the parts tables;
   then the video mode table. */

extern unsigned short k_gtos_part_owned_bitmap_offs[];

int part_owned_bits(int owned, int category)
{
    return owned + k_gtos_part_owned_bitmap_offs[category];
}

unsigned char k_gtos_part_field_offset_table[136] = {
    0x18, 0x0c, 0x14, 0x10, 0x00, 0x18, 0x18, 0x0c, 0x3c, 0x18, 0x08, 0x1c, 0x18, 0x18, 0x0c, 0x14,
    0x0c, 0x0c, 0x40, 0x0c, 0x30, 0x00, 0x00, 0x00, 0x04, 0x06, 0x08, 0x0a, 0x0c, 0x0e, 0x10, 0x12,
    0x14, 0x16, 0x18, 0x1a, 0x1c, 0x1e, 0x20, 0x22, 0x24, 0x26, 0x28, 0x2a, 0x2c, 0x00, 0x00, 0x00,
    0xa5, 0x00, 0xa5, 0x00, 0xa5, 0x00, 0xef, 0x01, 0xa5, 0x00, 0xa5, 0x00, 0xa5, 0x00, 0xef, 0x01,
    0xef, 0x01, 0x4a, 0x01, 0xef, 0x01, 0xef, 0x01, 0xef, 0x01, 0xa5, 0x00, 0x84, 0x00, 0xa5, 0x00,
    0xef, 0x01, 0xef, 0x01, 0xef, 0x01, 0x04, 0x06, 0x94, 0x02, 0x00, 0x00, 0x00, 0x00, 0x15, 0x00,
    0x2a, 0x00, 0x3f, 0x00, 0x7d, 0x00, 0x92, 0x00, 0xa7, 0x00, 0xbc, 0x00, 0xfa, 0x00, 0x38, 0x01,
    0x62, 0x01, 0xa0, 0x01, 0xde, 0x01, 0x1c, 0x02, 0x31, 0x02, 0x42, 0x02, 0x57, 0x02, 0x95, 0x02,
    0xd3, 0x02, 0x11, 0x03, 0xd2, 0x03, 0x00, 0x00,
};
asm("\t.globl\tk_gtmain_car_part_field_offsets\nk_gtmain_car_part_field_offsets = k_gtos_part_field_offset_table + 9\n"
    "\t.globl\tk_gtos_part_cat23_setting_off\nk_gtos_part_cat23_setting_off = k_gtos_part_field_offset_table + 36\n"
    "\t.globl\tk_gtos_part_paired_setting_off\nk_gtos_part_paired_setting_off = k_gtos_part_field_offset_table + 44\n"
    "\t.globl\tk_gtos_part_owned_bitmap_offs\nk_gtos_part_owned_bitmap_offs = k_gtos_part_field_offset_table + 62\n"
#if !defined(VERSION_US) && !defined(VERSION_EU)
    "\t.globl\tk_gtos_mdec_vlc_biased_base\nk_gtos_mdec_vlc_biased_base = k_gtos_part_field_offset_table + 124\n"
#endif
);

int k_gtos_exe_chain_stack_top = (int)0x801fff00u;

#if defined(VERSION_US) || defined(VERSION_EU)
VideoModeInfo k_gtos_video_mode_presets[8] = {
    { 0x0000, 256, 240, 256, 0, { 0x00f0, 0x0200, 0x0010, 0x00ff, 0x0000 } },
    { 0x0000, 320, 240, 0, 240, { 0x01e0, 0x0140, 0x0020, 0x001f, 0x001f } },
    { 0x0000, 368, 240, 384, 0, { 0x00f0, 0x0300, 0x0010, 0x0fff, 0x0000 } },
    { 0x0000, 512, 240, 512, 0, { 0x00f0, 0x0400, 0x0010, 0xffff, 0x0000 } },
    { 0x0000, 640, 240, 0, 240, { 0x01e0, 0x0280, 0x0020, 0x03ff, 0x03ff } },
    { 0x0000, 640, 256, 0, 256, { 0x0000, 0x0000, 0x0000, 0x03ff, 0x03ff } },
    { 0x0001, 640, 480, 0, 0, { 0x01e0, 0x0280, 0x0020, 0x03ff, 0x03ff } },
    { 0x0001, 640, 512, 0, 0, { 0x0000, 0x0000, 0x0000, 0x03ff, 0x03ff } },
};
asm("\t.globl\tk_gtos_mdec_vlc_biased_base\nk_gtos_mdec_vlc_biased_base = k_gtos_video_mode_presets + 4\n");
#else
VideoModeInfo k_gtos_video_mode_presets[7] = {
    { 0x0000, 256, 240, 256, 0, { 0x00f0, 0x0200, 0x0010, 0x00ff, 0x0000 } },
    { 0x0000, 320, 240, 0, 240, { 0x01e0, 0x0140, 0x0020, 0x001f, 0x001f } },
    { 0x0000, 368, 240, 384, 0, { 0x00f0, 0x0300, 0x0010, 0x0fff, 0x0000 } },
    { 0x0000, 512, 240, 512, 0, { 0x00f0, 0x0400, 0x0010, 0xffff, 0x0000 } },
    { 0x0000, 640, 240, 0, 240, { 0x01e0, 0x0280, 0x0020, 0x03ff, 0x03ff } },
    { 0x0001, 640, 480, 0, 0, { 0x01e0, 0x0280, 0x0020, 0x03ff, 0x03ff } },
    { 0x0001, 640, 512, 0, 0, { 0x0000, 0x0000, 0x0000, 0x03ff, 0x03ff } },
};
#endif
