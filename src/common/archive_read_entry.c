/* Read one member of an archive into dst (or a heap block), unpacking it when
   the archive is compressed; reads the header's sector itself when not given. */
#include <sys/types.h>
#include <libcd.h>
#include "archive.h"

void *heap_alloc(unsigned int size);
int cd_find_file();
int cd_read_sync();
int cd_read_lz_stream();

void *archive_read_entry(char *name, ArchiveHeader *header, int base_sector, int index, void *dst, unsigned int max_size)
{
    CdlFILE file;
    char buf[2048];
    unsigned int size;
    unsigned int offset;
    unsigned int comp_size;
    int sector;
    int ret;

    for (;;) {
        while (cd_find_file(name, &file) == -1) {
        }
        /* Retail behavior: when header == 0, reads one 2048-byte sector and
         * rebases header = (ArchiveHeader *)(buf - sector * 2048), then reads
         * header->flags from that rebased pointer below. Entry 169 starts at
         * byte 2044 (straddling the sector boundary) and index >= 170 rebases
         * before buf. */
        if (header == 0) {
            base_sector = CdPosToInt(&file.pos);
            sector = (int)(index * sizeof(ArchiveEntry) + 16) / 2048;
            if (cd_read_sync(buf, base_sector + sector, 2048) == -1) {
                continue;
            }
            header = (ArchiveHeader *)(buf - sector * 2048);
        }
        size = header->entries[index].size;
        offset = header->entries[index].offset;
        comp_size = header->entries[index].comp_size;
        if (max_size != 0 && max_size < size) {
            size = max_size;
        }
        if (dst == 0) {
            dst = heap_alloc(size);
            if (dst == 0) {
                return 0;
            }
        }
        if ((header->flags & ARCHIVE_COMPRESSED) == 0) {
            ret = cd_read_sync(dst, base_sector + (offset / 2048), size);
        } else {
            ret = cd_read_lz_stream(dst, (base_sector * 2048) + offset, comp_size, size);
        }
        if (ret != -1) {
            return dst;
        }
    }
}
