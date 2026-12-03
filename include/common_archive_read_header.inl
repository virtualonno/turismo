/* Read an archive's header: the fixed part and its entry table. */
#include <sys/types.h>
#include <libcd.h>
#include "archive.h"

void *heap_alloc(unsigned int);
void *crt_memcpy(void *, const void *, unsigned int);

void *archive_read_header(char *path, int *out_lba, void *buf, unsigned int size)
{
    CdlFILE file;
    char sector[2048];
    int has_buf = (buf != 0 && size != 0);

    for (;;) {
        int lba;
#if defined(VERSION_US) || defined(VERSION_EU)
        lba = *out_lba;
        if (path != 0) {
            if (common_cd_find_file(path, &file) == -1) {
                continue;
            }
            lba = CdPosToInt(&file.pos);
            *out_lba = lba;
        }
#else
        if (common_cd_find_file(path, &file) == -1) {
            continue;
        }
        lba = CdPosToInt(&file.pos);
        *out_lba = lba;
#endif
        if (has_buf) {
            if (common_cd_read_sync(buf, lba, size) != -1) {
                return buf;
            }
        } else {
            char *sec = sector;
            if (common_cd_read_sync(sec, lba, 2048) == -1) {
                continue;
            }
            {
                int count = ((ArchiveHeader *)sector)->count;
                size = count * sizeof(ArchiveEntry) + 16;
            }
            buf = heap_alloc(size);
            if (buf == 0) {
                return 0;
            }
            /* Retail behavior: copies full header size from the 2048-byte
             * stack sector before checking size <= 2048 (over-reads stack when
             * size > 2048, then overwrites the tail from disc). */
            crt_memcpy(buf, sec, size);
            if (size <= 2048) {
                return buf;
            }
            if (common_cd_read_sync((char *)buf + 2048, lba + 1, size - 2048) != -1) {
                return buf;
            }
        }
    }
}
