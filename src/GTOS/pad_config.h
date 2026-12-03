#ifndef GTOS_PAD_CONFIG_H
#define GTOS_PAD_CONFIG_H

/* Pad types a configuration holds bindings for. */
enum {
    PAD_KIND_DIGITAL,
    PAD_KIND_NEGCON,
    PAD_KIND_ANALOG
};

/* Action indices inside PadBindings.button[]. */
enum {
    PAD_ACTION_STEER = 2,
    PAD_ACTION_ACCEL = 3,
    PAD_ACTION_BRAKE = 4
};

/* The button code bound to each of the nine driving actions. */
struct PadBindings {
    unsigned char button[9];
};

/* Steering center/dead-zone/lock and accel/brake pedal endpoints for the neGcon. */
struct NegconAxisCalib {
    unsigned char steer_center;
    unsigned char steer_dead_zone;
    unsigned char steer_max_offset;
    unsigned char accel_lo;
    unsigned char accel_hi;
    unsigned char brake_lo;
    unsigned char brake_hi;
};

struct AnalogPadConfig {
    struct PadBindings bindings;
    struct NegconAxisCalib calib;
};

struct NegconConfig {
    struct PadBindings bindings;
    char axis[6];
};

/* A player's controller configuration: the bindings for each pad type and
   the analog pad's and neGcon's axis settings. */
struct PadConfig {
    unsigned char initialized;
    struct PadBindings digital;
    struct AnalogPadConfig analog;
    struct NegconConfig negcon;
};

extern struct PadBindings k_gtos_default_digital_ctrl_cfg;
extern struct AnalogPadConfig k_gtos_default_analog_ctrl_cfg;
extern struct NegconConfig k_gtos_default_negcon_ctrl_cfg;

#endif
