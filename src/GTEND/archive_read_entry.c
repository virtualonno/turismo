int common_cd_find_file() __asm__("cd_file_query_gtend");
int common_cd_read_sync() __asm__("cd_read_sync");
int common_cd_read_lz_stream() __asm__("cd_lzss_decompress");
#include "common_archive_read_entry.inl"
