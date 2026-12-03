#include "gt_crt.h"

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
