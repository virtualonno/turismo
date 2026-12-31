#include <sys/file.h>
#include "../gtmain_internal.h"
#include "memcard/mc_dir_frame.h"
#include "gt_crt.h"
#include "memcard/memcard_decls.h"

/* Memory card: creates a file of blocks 8 KB blocks on the selected card. */

int mc_create_file(char *name, int blocks)
{
    int created;

    if (mc_open_file_gtmenu(name, blocks << 16 | O_CREAT) != -1) {
        mc_close_file();
        created = 1;
    } else {
        created = 0;
    }
    return created;
}

int heap_largest_free(McDirFrame *dir, char *name)
{
    int i;

    for (i = 0; i < 15; i++) {
        if (dir[i].state == 0x51 && strcmp(dir[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}
