#ifndef ARCHIVE_CD_H
#define ARCHIVE_CD_H
#include "gt_config.h"

#include <sys/types.h>
#include <libcd.h>

int cd_find_file(char *name, CdlFILE *file);
int cd_read_sync(unsigned char *buf, int lba, unsigned int size);
int cd_read_lz_stream(unsigned char *dst, unsigned int offset, unsigned int src_len, unsigned int out_len);

extern unsigned char **g_cd_ring_ptrs;
extern unsigned char *g_cd_ring_cur_dst;
extern int g_cd_ring_write_idx;
extern int g_cd_ring_queued_cnt;
extern int g_cd_ring_rem_sectors;

#endif
