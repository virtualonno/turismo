#include "player_pad.h"
#include "gtmain_internal.h"

typedef struct {
    unsigned char header[4];
    unsigned char axes[16];
} PadRawPacket;

typedef struct {
    unsigned char center;
    unsigned char deadzone;
    unsigned char range;
} SteerCalibration;

typedef struct {
    unsigned char min;
    unsigned char max;
} PedalCalibration;

static int scale_analog_pedal(int axis_cfg, PlayerPad *pad, PadRawPacket *raw_pkt, PedalCalibration *cal, int invert_low_max)
{
    int value, min_val, max_val;

    if (axis_cfg < 16) {
        return 0;
    }
    value = raw_pkt->axes[axis_cfg & 0xf];
    min_val = cal->min;
    max_val = cal->max;
    if (value < min_val) {
        value = min_val;
    } else if (value > max_val) {
        value = max_val;
    }
    value = ((value - min_val) * 15) / (max_val - min_val);
    if (invert_low_max != 0 && max_val < 128) {
        value = 15 - value;
    }
    return value;
}

typedef struct {
    unsigned char rear_view;
    unsigned char change_view;
    unsigned char steer;
    unsigned char throttle;
    unsigned char brake;
    unsigned char reverse;
    unsigned char shift_up;
    unsigned char shift_down;
    unsigned char handbrake;
} PadButtonMap;


void map_player_pad_inputs(PlayerPad *pad, PadRawPacket *raw_pkt, PadButtonMap *map, SteerCalibration *steer_cal, PedalCalibration *accel_cal, PedalCalibration *brake_cal, int invert_low_max)
{
    int steer_cfg;
    int buttons;

    reset_player_pad_axes(pad);
    steer_cfg = map->steer;
    buttons = pad->buttons;
    if (steer_cfg < 16) {
        unsigned short raw = pad->raw.held;
        if (raw & 0x80) {
            buttons |= 1;
        }
        if (raw & 0x20) {
            buttons |= 2;
        }
        if ((buttons & 3) == 3) {
            buttons &= ~3;
        }
    } else {
        int val = raw_pkt->axes[steer_cfg & 0xf];
        int center = steer_cal->center;
        int range = steer_cal->range;
        int dead = steer_cal->deadzone;
        int neg = 0;

        val -= center;
        if (val < 0) {
            val = -val;
            neg = 1;
        }
        range -= dead;
        val -= dead;
        if (range == 0) {
            range = 1;
        }
        if (val < 0) {
            val = 0;
        } else if (val >= range) {
            val = range;
        }
        val = (val << 6) / range;
        if (neg) {
            val = -val;
        }
        pad->steer = val;
        pad->analog |= 1;
    }
    pad->buttons = buttons;

    pad->throttle = scale_analog_pedal(map->throttle, pad, raw_pkt, accel_cal, invert_low_max);
    pad->brake = scale_analog_pedal(map->brake, pad, raw_pkt, brake_cal, invert_low_max);
    if (map->throttle >= 16) {
        pad->analog |= 2;
    }
    if (map->brake >= 16) {
        pad->analog |= 4;
    }

    {
        unsigned short btn = pad->buttons;
        unsigned short raw = pad->raw.held;
        if ((raw >> map->throttle) & 1) {
            btn |= 0x4;
        }
        if ((raw >> map->brake) & 1) {
            btn |= 0x8;
        }
        if ((raw >> map->reverse) & 1) {
            btn |= 0x10;
        }
        if ((raw >> map->shift_up) & 1) {
            btn |= 0x20;
        }
        if ((raw >> map->shift_down) & 1) {
            btn |= 0x40;
        }
        if ((raw >> map->handbrake) & 1) {
            btn |= 0x80;
        }
        if ((raw >> map->rear_view) & 1) {
            btn |= 0x100;
        }
        if ((raw >> map->change_view) & 1) {
            btn |= 0x200;
        }
        pad->buttons = btn;
    }
}
