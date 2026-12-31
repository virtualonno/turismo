#include <sys/types.h>
#include "gt_errno.h"
#include <libcd.h>
#include "gt_crt.h"
#include "system/heap.h"
#include "../gtmenu_internal.h"
#include "cd/cd_decls.h"


unsigned char *cd_load_file(char *path, unsigned char *buf, unsigned int size, unsigned int unpacked_size)
{
    CdlFILE file;
    int ok_mask;
    int allocated;
    int lba;

    if (cd_find_file(path, &file) == -1) {
        return 0;
    }
    if (size == 0) {
        size = unpacked_size;
        if (unpacked_size == 0) {
            size = file.size;
        }
    }
    allocated = 0;
    if (buf == 0) {
        buf = heap_alloc(size);
        if (buf == 0) {
            errno = ENOMEM;
            return 0;
        }
        allocated = 1;
    }
    if (file.size < size) {
        size = file.size;
    }
    lba = CdPosToInt(&file.pos);
    if (unpacked_size == 0) {
        if (cd_read_sync((void *)buf, lba, size) != -1) {
            allocated = 0;
        }
    } else {
        if (cd_read_lz_stream(buf, lba << 11, size, unpacked_size) != -1) {
            allocated = 0;
        }
    }
    if (allocated != 0) {
        heap_free(buf);
        buf = 0;
    }
    ok_mask = -(errno == 0);
    return (void *)(ok_mask & (int)buf);
}

void cd_load_retry_hook(void)
{
}
