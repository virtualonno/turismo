#include "gt_crt.h"
#include "memcard/mc_dir_frame.h"
#include "../gtos_internal.h"

/* Memory card file read: reads whole 128-byte frames of a file and waits for the card. */

int mc_read_frames(int port, char *name, unsigned char *buf, int frame, int count)
{
    mc_select_port(port);
    if (mc_wait() != 1 || mc_io_read_start(name, buf, frame, count) == 0) {
        return 0;
    }
    return mc_wait() == 1;
}

/* Memory card: erases a file on the card in the given slot; 1 when it is gone. */

int mc_delete_file(int port, char *name)
{
    mc_select_port(port);
    if (mc_wait() == 1) {
        mc_io_erase_start((int)name);
        return mc_wait() == 1;
    } else {
        return 0;
    }
}

int mc_read_dir_frames(McDirFrame *dir)
{
    unsigned char buf[128];
    int i;
    for (i = 0; i < 15; i++) {
        if (mc_read_sector(i + 1, buf) == 0) {
            return 0;
        }
        crt_memcpy((char *)&dir[i], buf, 32);
    }
    return 1;
}

/* Memory card file save: writes whole 8 KB blocks, creating the file at that size if it cannot be opened. */

int mc_write_blocks(int slot, char *name, unsigned char *buf, int blocks)
{
    int sectors;
    int ok;

    mc_select_port(slot);
    sectors = blocks << 6;
    if (mc_wait() != 1) {
        ok = 0;
    } else {
        if (mc_io_write_start(name, buf, 0, sectors) == 0 && (mc_io_create_file(name, blocks) == 0 || mc_io_write_start(name, buf, 0, sectors) == 0)) {
            ok = 0;
        } else {
            ok = (unsigned char)((mc_wait() ^ 1) == 0);
        }
    }
    return ok;
}

/* Memory card sector of a file's sector: follows the file's block links through a directory copy. */

int mc_find_dir_entry(McDirFrame *entries, const char *name);

int mc_resolve_sector(McDirFrame *dir, char *name, int sector)
{
    int block;
    int card_sector;

    block = mc_find_dir_entry(dir, name);
    if (block != -1) {
        for (;;) {
            if ((unsigned char)((unsigned int)sector < 0x40) == 0) {
                block = dir[block].next;
                sector -= 0x40;
                if (block != -1) {
                    continue;
                }
            }
            break;
        }
        if (block != -1) {
            card_sector = (block << 6) + sector + 0x40;
        } else {
            card_sector = -1;
        }
    } else {
        card_sector = -1;
    }
    return card_sector;
}

/* Memory card: writes one 128-byte sector of the card; 1 on success. */

int mc_write_raw_sector(long sector, unsigned char *buf)
{
    if (mc_wait() != 1 || mc_io_raw_write_start(sector, buf) == 0) {
        return 0;
    }
    return mc_wait() == 1;
}

/* Memory card file write: writes whole 128-byte frames of a file and waits for the card. */

int mc_write_frames(int port, char *name, unsigned char *buf, int frame, int count)
{
    mc_select_port(port);
    if (mc_wait() != 1 || mc_io_write_start(name, buf, frame, count) == 0) {
        return 0;
    }
    return mc_wait() == 1;
}

/* Memory card: reads one 128-byte sector of the card; 1 on success. */

int mc_read_sector(long sector, unsigned char *buf)
{
    if (mc_wait() != 1 || mc_io_raw_read_start(sector, buf) == 0) {
        return 0;
    }
    return mc_wait() == 1;
}
