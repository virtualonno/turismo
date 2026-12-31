/* Reads a file from the CD, retrying until the read succeeds or fails for want of memory (errno 12). */
#include "gt_errno.h"
#include "gt_crt.h"

unsigned char *cd_load_file(char *path, unsigned char *buf, unsigned int size, unsigned int out_len);
void cd_load_retry_hook(void);

unsigned char *cd_load_file_retry(char *path, unsigned char *buf, unsigned int size, unsigned int out_len)
{
    void *result;

    for (;;) {
        result = cd_load_file(path, buf, size, out_len);
        if (result != 0 || errno == ENOMEM) {
            break;
        }
        cd_load_retry_hook();
    }
    return result;
}
