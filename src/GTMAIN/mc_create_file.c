/* Memory card: creates a file of blocks 8 KB blocks on the selected card. */
#include <sys/file.h>
#include "gtmain_internal.h"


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
