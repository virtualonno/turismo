/* Archive: unpacks one entry of an archive held in memory. */
#include "carcade.h"
#include "gtos_internal.h"

void *gtzip_decompress(unsigned char *dst_base, unsigned char *src, int rem);

void arc_unpack_entry(int arc, int index, int dst, int unpack_flags)
{
    CarcadeIndex *hdr = (CarcadeIndex *)arc;

    (void)unpack_flags;
    gtzip_decompress((unsigned char *)dst, (unsigned char *)(arc + hdr->entries[index].offset), hdr->entries[index].unpacked_size);
}
