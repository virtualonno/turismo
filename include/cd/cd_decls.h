#ifndef GT_CD_DECLS_H
#define GT_CD_DECLS_H

#include <sys/types.h>
#include <libcd.h>
#include "cd/archive.h"

typedef int (*CdSectorCb)(void);
struct Toc {
    unsigned char first;
    unsigned char last;
};
typedef struct {
    char tag[12];
    int size;
    unsigned char data[1];
} GtZip;
enum {
    ISO_WALK_IDLE = 0,
    ISO_WALK_PVD = 1,
    ISO_WALK_DIR = 2
};

unsigned char *archive_read_header(char *path, int *out_lba, unsigned char *buf, unsigned int size);
unsigned char *archive_read_entry(char *name, ArchiveHeader *header, int base_sector, int index, unsigned char *dst, unsigned int max_size);
extern void cd_send_cmd_async(int com, u_char *param);
extern char g_boot_pad_dma_buf[0x80];
extern unsigned char g_boot_pad_poll_buf[0x80];
extern int cd_toc_step_boot(void);
extern int (*g_gtos_cd_sector_callback)(void);
extern CdlLOC disc_check_loc;
extern unsigned char disc_check_mode[4];
extern unsigned char disc_check_track[4];
/* CD table-of-contents track entry (first/last or minute/second BCD pair). */
extern unsigned char *dir_find_record(char *name, int is_dir, unsigned char *buf);
/* A 12-byte NUL-padded "@(#)GT-ZIP" tag, the unpacked size, then the LZ77 stream. */
extern unsigned char *gtzip_unpack(unsigned char *dst, GtZip *zip);
extern void *g_boot_cd_root_dir_buf;
extern void iso_dir_cache_reset(void);
extern int system_dat_load(char *path, unsigned char *buf, int size);
extern int music_file_pos;
extern void stream_file_locate(void);
extern int xa_track_size;


int cd_find_file(char *name, CdlFILE *file);
void cd_idle_sync_cb(unsigned char intr, int *result);
unsigned char *cd_load_file_retry(char *path, unsigned char *buf, unsigned int size, unsigned int out_len);
int cd_poll_disc_ready(void);
extern void cd_read_ready_cb_boot(unsigned char intr, int *result);
void cd_reset_disc_state(void);
extern unsigned char *gtzip_decompress(unsigned char *dst_base, unsigned char *src, int rem);
char *path_resolve(char *dst, const char *src);

extern unsigned char g_cd_lz_abort;
extern unsigned char g_cd_last_cmd_code;
extern unsigned char *g_cd_last_cmd_param;
extern unsigned char g_iso_sector_buf[];

#endif
