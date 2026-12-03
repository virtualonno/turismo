/* Reads a file from the CD, retrying until the read succeeds or fails for want of memory. */
#include "gt_crt.h"
#include "gtmain_internal.h"


int cd_load_file_retry(int path, int buf, int size, int lz_size)
{
    int result;

    for (;;) {
        result = cd_read_file(path, buf, size, lz_size);
        if (result != 0 || errno == 12) {
            break;
        }
        cd_load_retry_hook();
    }
    return result;
}
