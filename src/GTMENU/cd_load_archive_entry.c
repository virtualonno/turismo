#include "archive.h"
int common_cd_find_file() __asm__("cd_search_file");
int common_cd_read_sync() __asm__("cd_read_sectors_sync");
int common_cd_read_lz_stream() __asm__("cd_read_lz_stream");
void *archive_read_entry(char *name, ArchiveHeader *header, int base_sector, int index, void *dst, unsigned int max_size) __asm__("cd_load_archive_entry");
#include "common_archive_read_entry.inl"
