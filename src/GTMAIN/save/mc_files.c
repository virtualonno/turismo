#include <sys/types.h>
#include <libapi.h>
#include "gt_crt.h"
#include "memcard/mc_dir_frame.h"
#include "../gtmain_internal.h"
#include "memcard/memcard_decls.h"
#include "../gtmain_data_externs.h"

/* Memory card file list: fills one kernel directory entry per file on the selected card. */


int mc_list_files(struct DIRENTRY *dir)
{
    char path[32];
    int count = 0;
    struct DIRENTRY *entry = dir;
    if (firstfile(mc_format_path_gtmenu(path, (char *)file_search_glob), entry) == entry) {
        do {
            count++;
            entry++;
        } while (nextfile(entry) == entry);
    }
    return count;
}

/* Memory card file read: reads whole 128-byte sectors of a file and waits for the card. */

int mc_read_frames(int port, char *name, unsigned char *buf, int sector, int count)
{
    mc_select_port(port);
    if (!(mc_wait() == 1 && mc_start_read(name, buf, sector, count) != 0)) {
        return 0;
    }
    return (unsigned char)((mc_wait() ^ 1) == 0);
}

/* Memory card file erase on the given port. */

int mc_delete_file(int port, char *name)
{
    mc_select_port(port);
    if (mc_wait() == 1) {
        mc_start_erase(name);
        return (unsigned char)((mc_wait() ^ 1) == 0);
    } else {
        return 0;
    }
}

/* Memory card directory read: copies the head of each of the card's 15 directory frames. */

int mc_read_dir_frames(McDirFrame *dir)
{
    unsigned char frame[128];
    int i;
    for (i = 0; i < 15; i++) {
        if (mc_read_sector(i + 1, frame) == 0) {
            return 0;
        }
        crt_memcpy((char *)&dir[i], (char *)frame, sizeof(McDirFrame));
    }
    return 1;
}

/* Memory card file save: writes whole 8 KB blocks, creating the file at that size if it cannot be opened. */

int mc_write_blocks(int port, char *name, unsigned char *buf, int blocks)
{
    int sectors;
    int ok;

    mc_select_port(port);
    sectors = blocks << 6;
    if (mc_wait() != 1) {
        ok = 0;
    } else {
        if (mc_start_write(name, buf, 0, sectors) == 0 && (mc_create_file(name, blocks) == 0 || mc_start_write(name, buf, 0, sectors) == 0)) {
            ok = 0;
        } else {
            ok = (unsigned char)((mc_wait() ^ 1) == 0);
        }
    }
    return ok;
}

/* Memory card sector of a file's sector: follows the file's block links through a directory copy. */

int mc_resolve_sector(McDirFrame *dir, char *name, int sector)
{
    int block;
    int card_sector;

    block = heap_largest_free(dir, name);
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

/* Memory card sector write on the selected card. */

int mc_write_raw_sector(long sector, unsigned char *buf)
{
    if (!(mc_wait() == 1 && mc_start_write_sector(sector, buf) != 0)) {
        return 0;
    }
    return (unsigned char)((mc_wait() ^ 1) == 0);
}

/* Memory card file write: writes whole 128-byte sectors of a file and waits for the card. */

int mc_write_frames(int port, char *name, unsigned char *buf, int sector, int count)
{
    mc_select_port(port);
    if (!(mc_wait() == 1 && mc_start_write(name, buf, sector, count) != 0)) {
        return 0;
    }
    return (unsigned char)((mc_wait() ^ 1) == 0);
}

/* Memory card sector read on the selected card. */

int mc_read_sector(long sector, unsigned char *buf)
{
    if (!(mc_wait() == 1 && mc_start_read_sector(sector, buf) != 0)) {
        return 0;
    }
    return (unsigned char)((mc_wait() ^ 1) == 0);
}

/* Memory card file load: reads a file's whole 8 KB blocks and waits for the card. */

int mc_read_blocks(int port, const char *name, unsigned char *buf, int blocks)
{
    mc_select_port(port);
    if (!(mc_wait() == 1 && mc_start_read((int)name, (int)buf, 0, blocks << 6) != 0)) {
        return 0;
    }
    return (unsigned char)((mc_wait() ^ 1) == 0);
}
