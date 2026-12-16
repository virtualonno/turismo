/* Converts a logical memory card port index to a BIOS channel number. */
#include "mc_port_to_channel.h"
int mc_port_to_channel(int port)
{
    return ((port & 4) << 2) | (port & 3);
}
