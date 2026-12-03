#ifndef GTMENU_GARAGE_CAR_H
#define GTMENU_GARAGE_CAR_H

/* One 0x60-byte car of the player's garage. code holds the car database
 * index in its low 12 bits and the colour above them. Each part field holds
 * the installed part's id plus one, or 0 when none of that PartType is fitted.
 * Taikenban GTMAIN (0x80044654) "machine parts status" labels for +0x00..+0x2c:
 *   00 carspec, 02 adjustment, 04 balance, 06 brake, 08 "brake controll",
 *   0a clutch, 0c compression, 0e computer, 10 displacement, 12 flywheel,
 *   14 gear, 16 intercooler, [18 weight_reduction], 1a muffler, 1c natune,
 *   1e port, 20 p shaft, 22 racingmodify, 24 front stabi, 26 rear stabi,
 *   28 front sus, [2a tires], 2c turbo. */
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
    char pad2e[0x2c];
    unsigned short dirt;
    char pad5c[4];
} GarageCar;

#endif
