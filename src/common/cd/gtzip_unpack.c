/* Unpacks a "@(#)GT-ZIP" image into dst, or into a new heap allocation when dst is null. */
#include "cd/cd_decls.h"
#include "system/heap.h"


unsigned char *gtzip_unpack(unsigned char *dst, GtZip *zip)
{
    int size = zip->size;

    if (dst == 0) {
        dst = heap_alloc(size);
        if (dst == 0) {
            return 0;
        }
    }
    return gtzip_decompress((unsigned char *)dst, zip->data, size);
}
