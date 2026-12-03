int common_cd_find_file(char *, void *) __asm__("cd_search_file");
int common_cd_read_sync(void *, int, unsigned int) __asm__("cd_read_sectors_sync");
void *archive_read_header(char *path, int *out_lba, void *buf, unsigned int size) __asm__("cd_open_archive_header");
#include "common_archive_read_header.inl"
