#ifndef GTEND_ARCHIVE_IO_H
#define GTEND_ARCHIVE_IO_H

#include "archive.h"

void *archive_read_header(char *path, int *out_lba, void *buf, unsigned int size);
void *archive_read_entry(char *name, ArchiveHeader *header, int base_sector, int index, void *dst, unsigned int max_size);

#endif
