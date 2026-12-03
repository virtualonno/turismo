/* Loads a disc file, trying again after every failure except running out of memory (error 12). */
#include "gtos_internal.h"
#include <sys/types.h>

int cd_load_file_sync(char *path, int buf, u_long size, u_long out_len);

enum {
    GTOS_CD_RETRY_ERR_NOMEM = 12
};

int cd_load_file_retry(int path, int buf, int size, int out_len)
{
    int image;

    for (;;) {
        image = cd_load_file_sync((char *)path, buf, size, out_len);
        if (image == 0 && g_crt_cwd_buf != GTOS_CD_RETRY_ERR_NOMEM) {
            cd_load_retry_hook();
            continue;
        }
        break;
    }
    return image;
}
