/* Memory card file load: reads a file's whole 8 KB blocks and waits for the card. */
#include "../gtos_internal.h"

int mc_read_blocks(int slot, const char *name, unsigned char *buf, int blocks)
{
    mc_select_port(slot);
    if (!(mc_wait() == 1 && mc_io_read_start(name, buf, 0, blocks << 6) != 0)) {
        return 0;
    }
    return (unsigned char)((mc_wait() ^ 1) == 0);
}
