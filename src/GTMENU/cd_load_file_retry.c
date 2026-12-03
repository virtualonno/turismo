/* Load a file from the CD, retrying until it loads or errno reads 12. */
#include "gt_crt.h"
#include "gtmenu_internal.h"


int cd_load_file_retry(char *path, int buf, unsigned int size, unsigned int unpacked_size)
{
    int loaded;

    for (;;) {
        loaded = cd_load_file(path, buf, size, unpacked_size);
        if (loaded != 0 || errno == 12) {
            break;
        }
        cd_load_retry_hook();
    }
    return loaded;
}
