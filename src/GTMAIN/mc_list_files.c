/* Memory card file list: fills one kernel directory entry per file on the selected card. */
#include <sys/types.h>
#include <libapi.h>
#include "gtmain_internal.h"

extern const char file_search_glob[4];


static int mc_list_files_gtmain(struct DIRENTRY *dir)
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
asm("\t.globl\tmc_list_files\nmc_list_files = mc_list_files_gtmain\n");
