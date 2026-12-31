#ifndef ARCHIVE_CD_H
#define ARCHIVE_CD_H
#include "gt_config.h"

#include <sys/types.h>
#include <libcd.h>

int cd_find_file(char *name, CdlFILE *file);
int cd_read_sync(unsigned char *buf, int lba, unsigned int size);
int cd_read_lz_stream(unsigned char *dst, unsigned int offset, unsigned int src_len, unsigned int out_len);

#endif
