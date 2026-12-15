#ifndef GTMENU_CARINF_DB_H
#define GTMENU_CARINF_DB_H
#include "gt_config.h"

#include "carinf_db_def.h"

#if GT_LOCALE_WEST
#define PART_TAIL_VAR int tail[2]
#else
#define PART_TAIL_VAR int tail[3]
#endif

typedef struct {
    unsigned char pad_0[14];
    unsigned short car_id;
    int price;
    int tail[3];
} RacingModPartRow;

typedef struct {
    unsigned char pad_1[16];
    unsigned short car_id;
    int price;
    int tail[2];
} EngineStepPartRow;

typedef struct {
    unsigned char pad_2[4];
    unsigned short car_id;
    int price;
    int tail[3];
} BrakePartRow;

typedef struct {
    unsigned char pad_3[8];
    unsigned char flag;
    unsigned short car_id;
    unsigned char pad_6[4];
    int price;
    int tail[2];
} BrakeControllerPartRow;

typedef struct {
    unsigned char pad_4[4];
    unsigned short car_id;
    unsigned char stage;
    int price;
    PART_TAIL_VAR;
} CompactPartRow;

typedef struct {
    unsigned char pad_7[1];
    unsigned char stage;
    unsigned short car_id;
    int price;
    int tail[3];
} WeightReductionPartRow;

typedef struct {
    unsigned char pad_5[16];
    unsigned short car_id;
    unsigned char pad_8[1];
    unsigned char stage;
    int price;
    int tail[3];
} NaTuningPartRow;

#endif
