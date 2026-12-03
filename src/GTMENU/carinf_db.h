#ifndef GTMENU_CARINF_DB_H
#define GTMENU_CARINF_DB_H

#include "carinf_db_def.h"

#if defined(VERSION_US) || defined(VERSION_EU)
#define PART_TAIL_VAR int tail[2]
#else
#define PART_TAIL_VAR int tail[3]
#endif

typedef struct {
    unsigned char pad[14];
    unsigned short car_id;
    int price;
    int tail[3];
} RacingModPartRow;

typedef struct {
    unsigned char pad[16];
    unsigned short car_id;
    unsigned short after_car_id_padding;
    int price;
    int tail[2];
} EngineStepPartRow;

typedef struct {
    unsigned char pad[4];
    unsigned short car_id;
    unsigned short after_car_id_padding;
    int price;
    int tail[3];
} BrakePartRow;

typedef struct {
    unsigned char pad[8];
    unsigned char flag;
    unsigned char after_flag_padding;
    unsigned short car_id;
    int before_price_padding;
    int price;
    int tail[2];
} BrakeControllerPartRow;

typedef struct {
    unsigned char pad[4];
    unsigned short car_id;
    unsigned char stage;
    unsigned char after_stage_padding;
    int price;
    PART_TAIL_VAR;
} CompactPartRow;

typedef struct {
    unsigned char lead_padding;
    unsigned char stage;
    unsigned short car_id;
    int price;
    int tail[3];
} WeightReductionPartRow;

typedef struct {
    unsigned char pad[16];
    unsigned short car_id;
    unsigned char after_car_id_padding;
    unsigned char stage;
    int price;
    int tail[3];
} NaTuningPartRow;

#endif
