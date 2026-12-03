#include "input_stream.h"
#include "gtmain_internal.h"

static short k_gtmain_replay_throttle_lut[16] = {
    0x0000, 0x0111, 0x0222, 0x0333, 0x0444, 0x0555, 0x0666, 0x0777,
    0x0889, 0x099a, 0x0aab, 0x0bbb, 0x0ccd, 0x0dde, 0x0eef, 0x1000,
};

typedef struct {
    short flags;
    short steer;
    short brake;
    short throttle;
    signed char f8;
    signed char f9;
    signed char fA;
} DecodedCarControls;

/* Analog channel bits in PlayerPad.analog (distinct from raw pad masks). */
#define PAD_ANALOG_STEER    1
#define PAD_ANALOG_THROTTLE 2
#define PAD_ANALOG_BRAKE    4

/* Input-stream modes for decode_car_controls (not CarCtrl enum values). */
#define CTRL_STREAM_RECORD_A 0
#define CTRL_STREAM_RECORD_B 1
#define CTRL_STREAM_PLAY     2

/* Mapped driving control bits in PlayerPad.buttons (not raw PS1 button masks). */
#define MAPPED_DRIVE_STEER_POS    1
#define MAPPED_DRIVE_STEER_NEG    2
#define MAPPED_DRIVE_THROTTLE_BIT 2
#define MAPPED_DRIVE_BRAKE_BIT    3
#define MAPPED_DRIVE_REVERSE_BIT  4
#define MAPPED_DRIVE_SHIFT_UP_BIT 5
#define MAPPED_DRIVE_SHIFT_DN_BIT 6
#define MAPPED_DRIVE_HANDBRAKE_BIT 7

void decode_car_controls(DecodedCarControls *dst, PlayerPad *pad, int mode, struct InputStream *input)
{
    unsigned short buttons;
    int flags;
    int steer;
    int pedal_val;

    if (g_gtmain_prestart_gear_select != 0) {
        pad->steer = 0;
        pad->throttle = 0;
        pad->brake = 0;
        pad->buttons &= 0xff00;
    }
    switch (mode) {
    case CTRL_STREAM_RECORD_A:
    case CTRL_STREAM_RECORD_B:
        input_stream_record(input, pad);
        break;
    case CTRL_STREAM_PLAY:
        input_stream_play(input, pad);
        break;
    }
    buttons = pad->buttons;
    flags = pad->analog;
    dst->f9 = (buttons >> MAPPED_DRIVE_REVERSE_BIT) & 1;
    dst->fA = (buttons >> MAPPED_DRIVE_HANDBRAKE_BIT) & 1;
    dst->f8 = ((buttons >> MAPPED_DRIVE_SHIFT_UP_BIT) & 1) - ((buttons >> MAPPED_DRIVE_SHIFT_DN_BIT) & 1);
    dst->flags = flags;
    if ((flags & PAD_ANALOG_STEER) == 0) {
        steer = 0;
        if (buttons & MAPPED_DRIVE_STEER_POS) {
            steer += 2;
        }
        if (buttons & MAPPED_DRIVE_STEER_NEG) {
            steer -= 2;
        }
    } else {
        steer = pad->steer;
        steer <<= 6;
        steer = -steer;
    }
    dst->steer = steer;
    if ((flags & PAD_ANALOG_THROTTLE) == 0) {
        pedal_val = (buttons >> MAPPED_DRIVE_THROTTLE_BIT) & 1;
    } else {
        pedal_val = k_gtmain_replay_throttle_lut[pad->throttle & 0xf];
    }
    dst->throttle = pedal_val;
#if defined(VERSION_US) || defined(VERSION_EU)
    if ((flags & PAD_ANALOG_BRAKE) == 0)
#else
    /* JP checks the throttle-analog bit (mask 2) for brake as well. */
    if ((flags & PAD_ANALOG_THROTTLE) == 0)
#endif
    {
        pedal_val = (buttons >> MAPPED_DRIVE_BRAKE_BIT) & 1;
    } else {
        pedal_val = k_gtmain_replay_throttle_lut[pad->brake & 0xf];
    }
    dst->brake = pedal_val;
}
