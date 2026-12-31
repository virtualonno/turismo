/* Creates a save file of the given block count on the selected memory card. */
#include <sys/file.h>
#include "../gtmenu_internal.h"

int mc_create_save_file(const char *name, int blocks)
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
