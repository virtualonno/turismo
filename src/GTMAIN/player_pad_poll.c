/* Reads a player's pad each frame and maps its buttons through the pad
 * configuration for the pad's type. */
#include "player_pad.h"
#include "gtmain_internal.h"

extern unsigned char g_gtmain_default_steer_axis_cal[];
extern unsigned char g_gtmain_default_pedal_axis_cal[];
void clear_player_pad(PlayerPad *pad);
void map_player_pad_inputs(PlayerPad *pad, void *raw_pkt, void *map, void *steer_cal, void *accel_cal, void *brake_cal, int invert_low_max);
void player_pad_update_gtmain(PadState *pad, unsigned char *buf);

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
            player_pad_update_gtmain((PadState *)&pad->raw, buf);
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
