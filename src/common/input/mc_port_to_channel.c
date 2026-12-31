/* Converts a logical memory card port index to a BIOS channel number. */
#include "memcard/memcard_decls.h"
int mc_port_to_channel(int port)
{
    return ((port & 4) << 2) | (port & 3);
}
