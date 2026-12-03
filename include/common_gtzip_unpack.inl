/* Unpacks a "@(#)GT-ZIP" image into dst, or into a new heap allocation when dst is null. */
#include "gtzip.h"
#include "heap.h"

void *gtzip_unpack(void *dst, GtZip *zip)
{
    int size = zip->size;

    if (dst == 0) {
        dst = heap_alloc(size);
        if (dst == 0) {
            return 0;
        }
    }
    return common_gtzip_decompress(dst, zip->data, size);
}
