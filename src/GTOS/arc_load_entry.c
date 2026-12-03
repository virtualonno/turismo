#include "archive.h"
int common_cd_find_file() __asm__("cd_find_file");
int common_cd_read_sync() __asm__("cd_read_sync");
int common_cd_read_lz_stream() __asm__("cd_lz77_decompress");
void *archive_read_entry(char *name, ArchiveHeader *header, int base_sector, int index, void *dst, unsigned int max_size) __asm__("arc_load_entry");
#include "common_archive_read_entry.inl"
