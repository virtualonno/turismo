#include <sys/types.h>
#include <libapi.h>
#include "gtos_internal.h"


int mc_list_files(char *entries)
{
    char buf[32];
    int n = 0;
    struct DIRENTRY *p = (struct DIRENTRY *)entries;
    if (firstfile(mc_format_path_gtos(buf, "*"), p) == p) {
        do {
            n++;
            p++;
        } while (nextfile(p) == p);
    }
    return n;
}
