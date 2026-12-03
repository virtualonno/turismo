#include "gtzip.h"
void *common_gtzip_decompress(void *, unsigned char *, int) __asm__("lz_decompress");
void *gtzip_unpack(void *dst, GtZip *zip) __asm__("lz_decompress_block");
#include "common_gtzip_unpack.inl"
