int common_cd_find_file(char *, void *) __asm__("cd_file_query_gtend");
int common_cd_read_sync(void *, int, unsigned int) __asm__("cd_read_sectors_sync");
#include "common_archive_read_header.inl"
