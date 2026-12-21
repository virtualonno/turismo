#ifndef CAR_SETUP_H
#define CAR_SETUP_H
#include "gt_config.h"

#include <sys/types.h>
#include "damper.h"

/* Car-parameter database tables (CARINF.DAT) for a car and its fitted parts.
 * Retail sub-table tags (@(#)): 13 SPEC, 14 ADJUST, 15 BALANCE, 16 BRAKE,
 * 17 BRKCTRL, 18 CLUTCH, 19 COMPRES, 20 COMPUTE, 21 DISPLAC, 22 FLYWHEL,
 * 23 GEAR, 24 INCOOL, 25 LWEIGHT, 26 MUFFLER, 27 NATUNE, 28 POLISH,
 * 29 PRPSHFT, 30 RACING, 31..32 STABILZ, 33 SUSPENS, 34 TIRE, 35 TURBINE. */
enum PartTableId {
    PART_TABLE_CAR = 13,
    PART_TABLE_ADJUSTMENT = 14,
    PART_TABLE_ENGINE_BALANCE = 15,
    PART_TABLE_BRAKES = 16,
    PART_TABLE_BRAKE_CTRL = 17,
    PART_TABLE_CLUTCH = 18,
    PART_TABLE_COMPRESSION = 19,
    PART_TABLE_COMPUTER = 20,
    PART_TABLE_DISPLACEMENT = 21,
    PART_TABLE_FLYWHEEL = 22,
    PART_TABLE_GEARBOX = 23,
    PART_TABLE_INTERCOOLER = 24,
    PART_TABLE_WEIGHT_RED = 25,
    PART_TABLE_MUFFLER = 26,
    PART_TABLE_NA_TUNE = 27,
    PART_TABLE_PORT_POLISH = 28,
    PART_TABLE_DRIVESHAFT = 29,
    PART_TABLE_RACING_MOD = 30,
    PART_TABLE_STABILIZER_F = 31,
    PART_TABLE_STABILIZER_R = 32,
    PART_TABLE_SUSPENSION = 33,
    PART_TABLE_TIRES = 34,
    PART_TABLE_TURBO = 35
};

/* Dispatch kinds for the per-slot table driving car spec reconstruction. */
enum PartDispatchKind {
    PART_DISPATCH_END = 0,
    PART_DISPATCH_COMMANDS = 1,
    PART_DISPATCH_BASE_CAR = 2,
    PART_DISPATCH_ENGINE_BALANCE = 3,
    PART_DISPATCH_BRAKE_CTRL = 4,
    PART_DISPATCH_GEARBOX = 5,
    PART_DISPATCH_MUFFLER = 6,
    PART_DISPATCH_NA_TUNE = 7,
    PART_DISPATCH_RACING_MOD = 8,
    PART_DISPATCH_STABILIZER_F = 9,
    PART_DISPATCH_STABILIZER_R = 10,
    PART_DISPATCH_SUSPENSION = 11,
    PART_DISPATCH_TURBO = 12
};

struct PartEntry {
    short type;
    short table;
    unsigned int *commands;
};

/* Car-parameter database rows of the adjustable parts, and the car record whose
   setup they fill.  Each part row carries the part's default settings, the
   min/max range and level count the setting sliders work over, and the id of
   the car it fits (what gtmain_part_fits_car compares). */

typedef struct SetupRange {
    u_char min;
    u_char max;
} SetupRange;

#if GT_LOCALE_WEST
#define CAR_SETUP_TAIL_PAD_16_20 0x10
#define CAR_SETUP_TAIL_PAD_14_18 14
#define CAR_SETUP_TAIL_PAD_28_32 0x1c
#else
#define CAR_SETUP_TAIL_PAD_16_20 0x14
#define CAR_SETUP_TAIL_PAD_14_18 18
#define CAR_SETUP_TAIL_PAD_28_32 0x20
#endif

typedef struct SuspensionPart {
    unsigned char pad_0[10];
    u_char camber_f;
    u_char ride_height_f;
    u_char spring_f;
    Damper damper_f;
    u_char camber_r;
    u_char ride_height_r;
    u_char spring_r;
    Damper damper_r;
    SetupRange camber_f_range;
    SetupRange ride_height_f_range;
    SetupRange spring_f_range;
    SetupRange damper_f_range[4];
    u_char damper_f_levels;
    SetupRange camber_r_range;
    SetupRange ride_height_r_range;
    SetupRange spring_r_range;
    SetupRange damper_r_range[4];
    u_char damper_r_levels;
    short car_id;
    unsigned char pad_1[CAR_SETUP_TAIL_PAD_16_20];
} SuspensionPart;

typedef struct StabilizerPart {
    u_char stabilizer;
    u_char levels;
    SetupRange range;
    short car_id;
    unsigned char pad_2[CAR_SETUP_TAIL_PAD_14_18];
} StabilizerPart;

typedef struct BrakePart {
    u_char brake_f;
    u_char brake_r;
    SetupRange brake_f_range;
    u_char brake_f_levels;
    SetupRange brake_r_range;
    u_char brake_r_levels;
    unsigned char pad_3[2];
    short car_id;
    unsigned char pad_4[16];
} BrakePart;

typedef struct TurboPart {
    unsigned char pad_5[0x10];
    u_char wastegate;
    unsigned char pad_6[6];
    SetupRange wastegate_range;
    short car_id;
    unsigned char pad_7[CAR_SETUP_TAIL_PAD_28_32];
} TurboPart;

typedef struct GearRange {
    short min;
    short max;
} GearRange;

/* gear_ratio and gear_range: 1st to 7th, then the final drive. */
typedef struct GearPart {
    u_char gear_count;
    u_short gear_ratio[8];
    GearRange gear_range[8];
    short car_id;
    unsigned char pad_8[CAR_SETUP_TAIL_PAD_16_20];
} GearPart;

typedef struct AeroPart {
    unsigned char pad_9[8];
    u_char downforce_f;
    u_char downforce_r;
    SetupRange downforce_f_range;
    SetupRange downforce_r_range;
    short car_id;
    unsigned char pad_10[0x10];
} AeroPart;

/* Engine Balance (table 15) and NA Tune (table 27) rows shift the rpm curve
   and limits upward by rpm_delta (in hundreds of rpm). */
typedef struct EngineRpmPart {
    u_char torque_curve_mult[16];
    unsigned char pad_11[2];
    u_char rpm_delta;
} EngineRpmPart;

/* Muffler (table 26) rows scale the torque curve and pick an exhaust sound bank. */
typedef struct MufflerPart {
    u_char torque_curve_mult[16];
    unsigned char pad_12[4];
    short exhaust_bank_id;
} MufflerPart;

/* car_id: the car's id in its low 12 bits (base table 13, @(#)SPEC).
   adjustment: table 14 (@(#)ADJUST).  parts[0..20]: fitted part rows for
   tables 15..35 (0 for none; parts[4] is table 19 @(#)COMPRES, emptied in
   retail).  Together car_id, adjustment, and parts[21] form the 23 contiguous
   u_short selection slots walked by build_car_spec_from_parts().
   Tuning part selection slot labels for offsets +0x00..+0x2c:
     00 carspec, 02 adjustment, 04 balance, 06 brake, 08 "brake controll",
     0a clutch, 0c compression, 0e computer, 10 displacement, 12 flywheel,
     14 gear, 16 intercooler, [18 weight reduction], 1a muffler, 1c natune,
     1e port, 20 p shaft, 22 racingmodify, 24 front stabi, 26 rear stabi,
     28 front sus, [2a tires], 2c turbo. */
typedef struct TuneCar {
    u_short car_id;
    u_short adjustment;
    u_short parts[21];
    u_short gear_ratio[8];
    u_char gear_count;
    u_char wastegate;
    u_char brake_f;
    u_char downforce_f;
    u_char stabilizer_f;
    u_char camber_f;
    u_char ride_height_f;
    u_char spring_f;
    Damper damper_f;
    u_char brake_f_level;
    u_char stabilizer_f_level;
    u_char damper_f_level;
    u_char brake_r;
    u_char downforce_r;
    u_char stabilizer_r;
    u_char camber_r;
    u_char ride_height_r;
    u_char spring_r;
    Damper damper_r;
    u_char brake_r_level;
    u_char stabilizer_r_level;
    u_char damper_r_level;
} TuneCar;

/* Reads a fitted part ID from TuneCar using a runtime byte offset from
   k_gtmain_car_part_slot_offsets[]. */
extern unsigned char k_gtmain_car_part_slot_offsets[];

static __inline__ u_short tune_car_part_at_offset(const TuneCar *car, unsigned int byte_offset)
{
    const u_short *slot = (const u_short *)((const u_char *)car + byte_offset);
    return *slot;
}

struct CarDbSectionEntry {
    int offset;
    int other[2];
};

struct CarDbGroupEntry {
    unsigned short nameIndex;
    char pad_13[32];
    unsigned short flag;
    char rest[72];
};

struct EntryList {
    char pad_14[14];
    unsigned short count;
    char rest[8];
    struct CarDbGroupEntry entries[1];
};

#if GT_LOCALE_WEST
#define CAR_DB_NAME_ENTRY_SIZE 424
#else
#define CAR_DB_NAME_ENTRY_SIZE 448
#endif

struct NameEntry {
    char name[CAR_DB_NAME_ENTRY_SIZE];
};

struct NameList {
    char pad_15[24];
    struct NameEntry entries[1];
};

struct PartSlotPair {
    char *name;
    char *value;
};

#endif
