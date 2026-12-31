#ifndef GTMENU_CARINF_DB_H
#define GTMENU_CARINF_DB_H
#include "gt_config.h"
#include "region.h"
#include "car/carinf_db_def.h"

typedef struct RacingModPartRow {
    unsigned char pad_0[14];
    unsigned short car_id;
    int price;
    int tail[3];
} RacingModPartRow;

typedef struct EngineStepPartRow {
    unsigned char pad_1[16];
    unsigned short car_id;
    int price;
    int tail[2];
} EngineStepPartRow;

typedef struct BrakePartRow {
    unsigned char pad_2[4];
    unsigned short car_id;
    int price;
    int tail[3];
} BrakePartRow;

typedef struct BrakeControllerPartRow {
    unsigned char pad_3[8];
    unsigned char flag;
    unsigned short car_id;
    unsigned char pad_6[4];
    int price;
    int tail[2];
} BrakeControllerPartRow;

typedef struct CompactPartRow {
    unsigned char pad_4[4];
    unsigned short car_id;
    unsigned char stage;
    int price;
    int tail[GT_PART_TAIL_COUNT];
} CompactPartRow;

typedef struct WeightReductionPartRow {
    unsigned char pad_7[1];
    unsigned char stage;
    unsigned short car_id;
    int price;
    int tail[3];
} WeightReductionPartRow;

typedef struct NaTuningPartRow {
    unsigned char pad_5[16];
    unsigned short car_id;
    unsigned char pad_8[1];
    unsigned char stage;
    int price;
    int tail[3];
} NaTuningPartRow;

typedef struct ClutchPartRow { int before_price[3]; int price; int tail[GT_PART_TAIL_COUNT]; } ClutchPartRow;
typedef struct EngineAuxPartRow { int before_price[5]; int price; int tail[GT_PART_TAIL_COUNT]; } EngineAuxPartRow;
typedef struct TransmissionPartRow { int before_price[14]; int price; int tail[GT_PART_TAIL_COUNT]; } TransmissionPartRow;
typedef struct MufflerPartRow { int before_price[6]; int price; int tail[GT_PART_TAIL_COUNT]; } MufflerPartRow;
typedef struct TurbinePartRow { int before_price[11]; int price; int tail[GT_PART_TAIL_COUNT]; } TurbinePartRow;
typedef struct SuspensionPartRow { int before_price[15]; int price; int tail[GT_PART_TAIL_COUNT]; } SuspensionPartRow;

typedef struct ClutchPartRecord { unsigned char pad_0[6]; unsigned short car_id; unsigned char stage; unsigned char pad_1[3]; int price; int tail[GT_PART_TAIL_COUNT]; } ClutchPartRecord;
typedef struct ComputerPartRecord { unsigned char pad_0[16]; unsigned short car_id; unsigned char flag; int price; int tail[GT_PART_TAIL_COUNT]; } ComputerPartRecord;
typedef struct TransmissionPartRecord { unsigned char pad_0[1]; unsigned char stage; unsigned char pad_1[48]; unsigned short car_id; unsigned char pad_2[4]; int price; int tail[GT_PART_TAIL_COUNT]; } TransmissionPartRecord;
typedef struct IntercoolerPartRecord { unsigned char pad_0[16]; unsigned short car_id; unsigned char stage; int price; int tail[GT_PART_TAIL_COUNT]; } IntercoolerPartRecord;
typedef struct Part1A { unsigned char pad_0[16]; unsigned short car_id; unsigned char stage; unsigned char pad_1[5]; int price; int tail[GT_PART_TAIL_COUNT]; } Part1A;
typedef struct SuspensionPartRecord { unsigned char pad_0[54]; unsigned short car_id; unsigned char stage; unsigned char pad_1[3]; int price; int tail[GT_PART_TAIL_COUNT]; } SuspensionPartRecord;
typedef struct TurboPartRecord { unsigned char pad_0[26]; unsigned short car_id; unsigned char pad_1[15]; unsigned char stage; int price; int tail[GT_PART_TAIL_COUNT]; } TurboPartRecord;

typedef struct PartNameRowRacingMod {
    unsigned char before_name[0x1c];
    unsigned char name_idx;
    unsigned char tail[3];
} PartNameRowRacingMod;

typedef struct PartNameRowSuspension {
    unsigned char before_name[0x39];
    unsigned char name_idx;
    unsigned char tail[14];
} PartNameRowSuspension;

typedef struct PartNameRowCompact {
    unsigned char before_name[0x07];
    unsigned char name_idx;
    unsigned char tail[12];
} PartNameRowCompact;

typedef struct PartNameRowTransmission {
    unsigned char before_name[0x34];
    unsigned short name_idx;
    unsigned char tail[14];
} PartNameRowTransmission;

typedef struct PartNameRowClutch {
    unsigned char before_name[0x09];
    unsigned char name_idx;
    unsigned char tail[14];
} PartNameRowClutch;

typedef struct PartNameRowMuffler {
    unsigned char before_name[0x16];
    unsigned char name_idx;
    unsigned char tail[13];
} PartNameRowMuffler;

typedef struct PartNameRowIntercooler {
    unsigned char before_name[0x13];
    unsigned char name_idx;
    unsigned char tail[12];
} PartNameRowIntercooler;

typedef struct PartNameRowNaTuning {
    unsigned char before_name[0x20];
    unsigned char name_idx;
    unsigned char tail[3];
} PartNameRowNaTuning;

typedef struct PartNameRowTurbine {
    unsigned char before_name[0x1e];
    unsigned char name_idx;
    unsigned char tail[25];
} PartNameRowTurbine;

typedef struct PartNameRowWeightRed {
    unsigned char before_name[0x10];
    unsigned char name_idx;
    unsigned char tail[3];
} PartNameRowWeightRed;

typedef union PartNameTable {
    CarinfTable header;
    struct { CarinfTable hdr; PartNameRowRacingMod rows[1]; } racing_mod;
    struct { CarinfTable hdr; PartNameRowSuspension rows[1]; } suspension;
    struct { CarinfTable hdr; PartNameRowCompact rows[1]; } compact;
    struct { CarinfTable hdr; PartNameRowTransmission rows[1]; } transmission;
    struct { CarinfTable hdr; PartNameRowClutch rows[1]; } clutch;
    struct { CarinfTable hdr; PartNameRowMuffler rows[1]; } muffler;
    struct { CarinfTable hdr; PartNameRowIntercooler rows[1]; } intercooler;
    struct { CarinfTable hdr; PartNameRowNaTuning rows[1]; } na_tuning;
    struct { CarinfTable hdr; PartNameRowTurbine rows[1]; } turbine;
    struct { CarinfTable hdr; PartNameRowWeightRed rows[1]; } weight_red;
} PartNameTable;

typedef union PartPriceRow {
    struct {
        unsigned char before_price[0x04];
        int price;
    } weight_reduction;
    struct {
        unsigned char before_price[0x08];
        int price;
    } compact;
    struct {
        unsigned char before_price[0x0c];
        int price;
    } clutch;
    struct {
        unsigned char before_price[0x10];
        int price;
    } racemod_or_brake_ctrl;
    struct {
        unsigned char before_price[0x14];
        int price;
    } engine_tune;
    struct {
        unsigned char before_price[0x18];
        int price;
    } muffler;
    struct {
        unsigned char before_price[0x2c];
        int price;
    } turbine;
    struct {
        unsigned char before_price[0x38];
        int price;
    } transmission;
    struct {
        unsigned char before_price[0x3c];
        int price;
    } suspension;
} PartPriceRow;

typedef struct PartRowRacingMod {
    unsigned char before_car_id[14];
    unsigned short car_id;
    unsigned char tail[16];
} PartRowRacingMod;

typedef struct PartRowBrakes {
    unsigned char before_stage[3];
    unsigned char stage;
    unsigned short car_id;
    unsigned char tail[18];
} PartRowBrakes;

typedef struct PartRowSuspension {
    unsigned char before_car_id[54];
    unsigned short car_id;
    unsigned char stage;
    unsigned char tail[15 + PART_VAR_TAIL_EXTRA];
} PartRowSuspension;

typedef struct PartRowTransmission {
    unsigned char lead;
    unsigned char stage;
    unsigned char between_stage_and_car_id[48];
    unsigned short car_id;
    unsigned char tail[16 + PART_VAR_TAIL_EXTRA];
} PartRowTransmission;

typedef struct PartRowClutch {
    unsigned char before_car_id[6];
    unsigned short car_id;
    unsigned char stage;
    unsigned char tail[15 + PART_VAR_TAIL_EXTRA];
} PartRowClutch;

typedef struct PartRowMuffler {
    unsigned char before_car_id[16];
    unsigned short car_id;
    unsigned char stage;
    unsigned char tail[17 + PART_VAR_TAIL_EXTRA];
} PartRowMuffler;

typedef struct PartRowEngineAux {
    unsigned char before_car_id[16];
    unsigned short car_id;
    unsigned char stage;
    unsigned char tail[13 + PART_VAR_TAIL_EXTRA];
} PartRowEngineAux;

typedef struct PartRowEngineStep {
    unsigned char before_car_id[16];
    unsigned short car_id;
    unsigned char tail[14];
} PartRowEngineStep;

typedef struct PartRowNaTuning {
    unsigned char before_car_id[16];
    unsigned short car_id;
    unsigned char after_car_id;
    unsigned char stage;
    unsigned char tail[16];
} PartRowNaTuning;

typedef struct PartRowTurbine {
    unsigned char before_car_id[26];
    unsigned short car_id;
    unsigned char between_car_id_and_stage[15];
    unsigned char stage;
    unsigned char tail[12 + PART_VAR_TAIL_EXTRA];
} PartRowTurbine;

typedef struct PartRowWeightRed {
    unsigned char before_car_id[2];
    unsigned short car_id;
    unsigned char tail[16];
} PartRowWeightRed;

typedef struct PartRowCompact {
    unsigned char before_car_id[4];
    unsigned short car_id;
    unsigned char stage;
    unsigned char tail[13 + PART_VAR_TAIL_EXTRA];
} PartRowCompact;

#endif
