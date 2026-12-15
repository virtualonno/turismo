#include "gt_crt.h"
#include <sys/types.h>
#include <libcd.h>
#include "heap.h"
#include "gtos_internal.h"
/* Load a disc file into memory, decompressing it when out_len is given;
   a buffer is allocated when none is passed. */

int cd_find_file(const char *name, CdlFILE *file);

enum {
    GTOS_CD_LOAD_ERR_OK = 0,
    GTOS_CD_LOAD_ERR_NOMEM = 12
};

void *cd_load_file(char *path, void *buf, unsigned int size, unsigned int out_len)
{
    CdlFILE file;
    int allocated;
    u_long file_size;
    int pos;
    int mask;

    if (cd_find_file(path, &file) == -1) {
        return 0;
    }
    if (size == 0 && (size = out_len) == 0) {
        size = file.size;
    }
    allocated = 0;
    if (buf == 0) {
        buf = heap_alloc(size);
        allocated = 1;
        if (buf == 0) {
            errno = GTOS_CD_LOAD_ERR_NOMEM;
            return 0;
        }
    }
    file_size = file.size;
    if (file_size < size) {
        size = file_size;
    }
    pos = CdPosToInt(&file.pos);
    if (out_len == 0) {
        if (cd_read_sync((void *)buf, pos, size) != -1) {
            allocated = 0;
        }
    } else {
        if (cd_read_lz_stream(buf, pos << 11, size, out_len) != -1) {
            allocated = 0;
        }
    }
    if (allocated != 0) {
        heap_free(buf);
        buf = 0;
    }
    mask = errno == GTOS_CD_LOAD_ERR_OK ? -1 : 0;
    return (void *)(mask & (int)buf);
}

void cd_load_retry_hook(void)
{
}
