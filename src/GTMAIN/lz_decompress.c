void *gtzip_decompress(unsigned char *dst_base, unsigned char *src, int rem) __asm__("lz_decompress");
#include "common_gtzip_decompress.inl"
asm("\t.globl\tlz77_decompress\nlz77_decompress = lz_decompress\n");
