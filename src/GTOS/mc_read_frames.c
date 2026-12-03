/* Memory card file read: reads whole 128-byte frames of a file and waits for the card. */
#include "gtos_internal.h"

int mc_read_frames(int port, char *name, void *buf, int frame, int count)
{
    mc_select_slot(port);
    if (mc_io_wait() != 1 || mc_io_read_start(name, buf, frame, count) == 0) {
        return 0;
    }
    return mc_io_wait() == 1;
}

/* Memory card: erases a file on the card in the given slot; 1 when it is gone. */

int mc_delete_file(int slot, int name)
{
    mc_select_slot(slot);
    if (mc_io_wait() == 1) {
        mc_io_erase_start(name);
        return mc_io_wait() == 1;
    } else {
        return 0;
    }
}
