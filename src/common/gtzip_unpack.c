/* Unpacks a "@(#)GT-ZIP" image into dst, or into a new heap allocation when dst is null. */
#include "gtzip.h"
#include "heap.h"
#include "gtzip_unpack.h"

void *gtzip_decompress(unsigned char *dst_base, unsigned char *src, int rem);

void *gtzip_unpack(void *dst, GtZip *zip)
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
