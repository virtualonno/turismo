#include "gtmain_internal.h"
#include "player_pad.h"

/* Player pad: clears the analog mask and centres the steering, accelerator and brake axes. */

void reset_player_pad_axes(char *pad)
{
    pad[0x52] = 0;
    pad[0x53] = -128;
    pad[0x54] = 0;
    pad[0x55] = 0;
}

/* Player pad: disconnects a pad and clears its buttons, controls and axes. */

void player_pad_init(PadState *pad);

void clear_player_pad(PlayerPad *pad)
{
    pad->connected = 0;
    player_pad_init(&pad->raw);
    pad->pressed = 0;
    pad->buttons = 0;
    reset_player_pad_axes(pad);
}

extern unsigned char g_gtmain_active_event_kind;
extern char g_gtmain_p2_controller_port;
extern char g_gtmain_p1_controller_port;
extern KeyRepeat g_key_repeat_default;
extern char g_gtmain_p1_pad_state[];
extern char g_gtmain_aux_pad_state[];
extern char g_gtmain_p2_pad_state[];
extern char g_gtmain_p1_controller_config[];
extern char g_gtmain_p2_controller_config[];
void init_pad_config(unsigned char *controller_cfg);

void init_player_pads(void)
{
    PlayerPad *p1;
    PlayerPad *p2;
    PlayerPad *aux;

    g_gtmain_p2_controller_port = -1;
    g_gtmain_p1_controller_port = 0;
    if (g_gtmain_active_event_kind == 2) {
        g_gtmain_p2_controller_port = 4;
    }
    init_pad_config(g_gtmain_p1_controller_config);
    init_pad_config(g_gtmain_p2_controller_config);
    p1 = (PlayerPad *)g_gtmain_p1_pad_state;
    {
        unsigned char *p = &g_key_repeat_default.delay;
        unsigned char *q;
        *p = 15;
        q = p + 1;
        *q = 5;
    }
    clear_player_pad(p1);
    p2 = (PlayerPad *)g_gtmain_p2_pad_state;
    clear_player_pad(p2);
    aux = (PlayerPad *)g_gtmain_aux_pad_state;
    clear_player_pad(aux);
    aux->port = -1;
    p1->port = g_gtmain_p1_controller_port;
    p2->port = g_gtmain_p2_controller_port;
}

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

/* Reads a player's pad each frame and maps its buttons through the pad
 * configuration for the pad's type. */

extern unsigned char g_gtmain_default_steer_axis_cal[];
extern unsigned char g_gtmain_default_pedal_axis_cal[];
void player_pad_update(PadState *pad, unsigned char *buf);

enum {
    POLL_PAD_TYPE_ANALOG_JOY = 0x50,
    POLL_PAD_TYPE_ANALOG_PAD = 0x70
};

void poll_player_pad(PlayerPad *pad, unsigned char *config)
{
    short port;
    unsigned char *buf;
    unsigned char was_connected;
    unsigned short last_buttons;
    int type;
    unsigned short buttons;
    int pressed;

    port = pad->port;
    if (port != -1) {
        buf = pad_raw_buffer(port);
        if (buf[0] != 0) {
            if (pad->connected != 0) {
                clear_player_pad(pad);
            }
        } else {
            was_connected = pad->connected;
            last_buttons = pad->buttons;
            pad->connected = 1;
            pad->buttons = 0;
            pad->analog = 0;
            player_pad_update((PadState *)&pad->raw, buf);
            type = buf[1] & 0xf0;
            pad->type = type;
            switch (type & 0xff) {
            case PAD_TYPE_DIGITAL:
                map_player_pad_inputs(pad, buf, config + 1, g_gtmain_default_steer_axis_cal, g_gtmain_default_pedal_axis_cal, g_gtmain_default_pedal_axis_cal, 0);
                break;
            case PAD_TYPE_NEGCON:
                map_player_pad_inputs(pad, buf, config + 0xa, config + 0x13, config + 0x16, config + 0x18, 0);
                pad->analog |= 8;
                break;
            case POLL_PAD_TYPE_ANALOG_JOY:
            case POLL_PAD_TYPE_ANALOG_PAD:
                map_player_pad_inputs(pad, buf, config + 0x1a, g_gtmain_default_steer_axis_cal, config + 0x23, config + 0x25, 1);
                break;
            default:
                clear_player_pad(pad);
                break;
            }
            buttons = pad->buttons;
            pressed = buttons & (buttons ^ last_buttons);
            if (was_connected == 0) {
                pressed = 0;
            }
            pad->pressed = pressed;
        }
    }
}

void update_player_pads(void)
{
    pad_update();
    poll_player_pad(g_gtmain_p1_pad_state, g_gtmain_p1_controller_config);
    poll_player_pad(g_gtmain_p2_pad_state, g_gtmain_p2_controller_config);
    poll_player_pad(g_gtmain_aux_pad_state, g_gtmain_p1_controller_config);
}
