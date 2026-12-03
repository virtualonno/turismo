/* Finds the first connected pad that is a digital pad or a neGcon. */
#include "player_pad.h"
#include "boot_internal.h"
#include "frame_loop.h"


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

int g_boot_frame_vblank_count;
FrameLoop *g_boot_frame_loop;
