/* Active pad tracking: remembers the first connected digital/neGcon pad,
   resets its state when the port changes, and decodes its packet each frame. */
#include "player_pad.h"
#include "boot_internal.h"
#include "frame_loop.h"

int g_boot_active_pad_port = -1;    /* port active_pad_find last found; -1: none */
static PadState g_boot_pad_input_state;

void pad_state_reset(PadState *pad);
void pad_decode_packet(PadState *pad, PadPacket *packet);

static void active_pad_reset(void)
{
    pad_state_reset(&g_boot_pad_input_state);
    g_boot_active_pad_port = -1;
}

int active_pad_find(void)
{
    unsigned int mask = g_boot_pad_mgr_state[0];
    unsigned int port;

    for (port = 0; port < 8; port++) {
        if (mask & (1 << port)) {
            unsigned char *packet = pad_get_packet(port);
            unsigned int id = packet[1];
            if ((id & 0xf0) == PAD_TYPE_NEGCON) {
                return port;
            }
            if ((id & 0xf0) == PAD_TYPE_DIGITAL) {
                return port;
            }
        }
    }
    return -1;
}

static PadState *active_pad_poll(void)
{
    PadState *pad = &g_boot_pad_input_state;
    int port = active_pad_find();
    PadState *ret;

    if (port != g_boot_active_pad_port) {
        pad_state_reset(pad);
    }
    g_boot_active_pad_port = port;
    if (port != -1) {
        pad_decode_packet(pad, pad_get_packet(port));
        ret = pad;
    } else {
        ret = 0;
    }
    return ret;
}

int g_boot_frame_vblank_count;
FrameLoop *g_boot_frame_loop;
