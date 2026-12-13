/* Archive: unpacks one entry of an archive held in memory. */
#include "carcade.h"
#include "gtos_internal.h"

void *gtzip_decompress();

void arc_unpack_entry(int arc, int index, int dst, int unpack_flags)
{
    CarcadeIndex *hdr = (CarcadeIndex *)arc;

    gtzip_decompress(dst, arc + hdr->entries[index].offset, hdr->entries[index].unpacked_size, unpack_flags);
}
