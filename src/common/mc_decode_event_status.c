/* Decodes BIOS memory-card event status bits to a driver status code. */
#include "mc_decode_event_status.h"
int mc_decode_event_status(int ev_bits)
{
    if (ev_bits & 0x22) {
        return 2;
    }
    if (ev_bits & 0x44) {
        return 3;
    }
    if (ev_bits & 0x88) {
        return 4;
    }
    if (ev_bits & 0x11) {
        return 1;
    }
    return 0;
}
