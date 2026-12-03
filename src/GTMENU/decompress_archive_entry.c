/* Unpacks one entry of a PSLZ archive held in memory: its 12-byte entries begin at 0x10,
   each holding the entry's offset from the archive, its packed size and its size. */
#include "archive.h"
#include "gtmenu_internal.h"

void *gtzip_decompress(void *, void *, int);

int decompress_archive_entry(int archive, int index, int dst, int max_size)
{
    ArchiveHeader *entry;

    entry = (ArchiveHeader *)(archive + (((index << 1) + index) << 2));
    return (int)gtzip_decompress((void *)dst, (void *)(archive + entry->entries[0].offset), entry->entries[0].size);
}
