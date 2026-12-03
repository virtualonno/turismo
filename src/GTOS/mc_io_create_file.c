#include "gtos_internal.h"
#include "gt_crt.h"

/* Memory card: creates a file of the given number of blocks; 1 on success. */

int mc_io_create_file(int name, int blocks)
{
    int ok;

    if (mc_open_file_gtos(name, blocks << 0x10 | 0x200) != -1) {
        mc_close_file();
        ok = 1;
    } else {
        ok = 0;
    }
    return ok;
}

typedef struct {
    int type;
    char before_name_padding[6];
    char name[22];
} Entry;

int mc_find_dir_entry(Entry *entries, const char *name)
{
    int i;

    for (i = 0; i < 15; i++) {
        if (entries[i].type == 0x51 && strcmp(entries[i].name, name) == 0)
            return i;
    }
    return -1;
}
