/* Archive: unpacks one entry of an archive held in memory. */
#include "../carcade.h"
#include "../gtos_internal.h"
#include "cd/cd_decls.h"


void arc_unpack_entry(int arc, int index, int dst, int unpack_flags)
{
    CarcadeIndex *hdr = (CarcadeIndex *)arc;

    gtzip_decompress((unsigned char *)dst, (unsigned char *)(arc + hdr->entries[index].offset), hdr->entries[index].unpacked_size);
}
