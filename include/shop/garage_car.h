#ifndef GT_GARAGE_CAR_H
#define GT_GARAGE_CAR_H

#include "physics/engine_curve.h"

/* One 0x60-byte car of the player's garage. code holds the car database
 * index in its low 12 bits and the colour above them. Each part field holds
 * the installed part's id plus one, or 0 when none of that PartType is fitted.
 * Part status slots at +0x00..+0x2c:
 *   00 carspec, 02 adjustment, 04 balance, 06 brake, 08 brake_controller,
 *   0a clutch, 0c compression, 0e computer, 10 displacement, 12 flywheel,
 *   14 gear, 16 intercooler, 18 weight_reduction, 1a muffler, 1c natune,
 *   1e port, 20 p_shaft, 22 racingmodify, 24 front_stabi, 26 rear_stabi,
 *   28 front_sus, 2a tires, 2c turbo. */
typedef struct {
    unsigned short code;
    short adjustment;
    unsigned short engine_balance;
    unsigned short brakes;
    unsigned short brake_controller;
    unsigned short clutch;
    unsigned short compression;
    unsigned short rom_tuning;
    unsigned short displacement_increase;
    unsigned short flywheel;
    unsigned short transmission;
    unsigned short intercooler;
    unsigned short weight_reduction;
    unsigned short muffler;
    unsigned short na_tuning;
    unsigned short port_polish;
    unsigned short drive_shaft;
    unsigned short racing_modification;
    unsigned short front_stabilizer;
    unsigned short rear_stabilizer;
    unsigned short suspension;
    unsigned short tires;
    unsigned short turbine;
    /* Same setup as TuneCar, followed by the garage-only state. */
    unsigned short gear_ratio[8];
    unsigned char gear_count;
    unsigned char wastegate;
    unsigned char brake_f;
    unsigned char downforce_f;
    unsigned char stabilizer_f;
    unsigned char camber_f;
    unsigned char ride_height_f;
    unsigned char spring_f;
    Damper damper_f;
    unsigned char brake_f_level;
    unsigned char stabilizer_f_level;
    unsigned char damper_f_level;
    unsigned char brake_r;
    unsigned char downforce_r;
    unsigned char stabilizer_r;
    unsigned char camber_r;
    unsigned char ride_height_r;
    unsigned char spring_r;
    Damper damper_r;
    unsigned char brake_r_level;
    unsigned char stabilizer_r_level;
    unsigned char damper_r_level;
    unsigned short dirt;
    unsigned char pad_0[3];
    unsigned char special_model;
} GarageCar;


extern int car_fitted_parts_value(GarageCar *car);
extern void garage_pack_car_ids(void);
extern void garage_unpack_car_ids(void);
extern int get_racing_mod_color(void);

#endif
