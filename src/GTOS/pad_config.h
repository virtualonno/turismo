#ifndef GTOS_PAD_CONFIG_H
#define GTOS_PAD_CONFIG_H

#include "pad_action_rear_view.h"
#include "pad_bind_actions.h"

/* Pad types a configuration holds bindings for. */
enum {
    PAD_KIND_DIGITAL,
    PAD_KIND_NEGCON,
    PAD_KIND_ANALOG
};

/* Detected controller device kinds tracked by options screen input setup. */
enum {
    PAD_DEV_DIGITAL = 0,
    PAD_DEV_ANALOG = 1,
    PAD_DEV_NEGCON = 2,
    PAD_DEV_NONE = 3
};

/* Additional PlayStation controller type nibbles recognized by pad setup. */
enum {
    PAD_TYPE_ANALOG_JOY = 0x50,
    PAD_TYPE_ANALOG_PAD = 0x70
};

/* Special steering and analog-axis button codes. */
enum {
    PAD_CODE_DPAD_STEER = 7,
    PAD_CODE_ANALOG_BASE = 16,
    PAD_CODE_STICK_L_X = 16,
    PAD_CODE_STICK_L_Y = 17,
    PAD_CODE_STICK_R_X = 18,
    PAD_CODE_STICK_R_Y = 19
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

typedef struct PadProfile {
    unsigned char initialized;
    PadActionMap digital;
    PadActionMap negcon;
    unsigned char negcon_calib[7];
    AnalogBindings analog;
} PadProfile;

#endif
