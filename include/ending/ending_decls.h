#ifndef GT_ENDING_DECLS_H
#define GT_ENDING_DECLS_H

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libetc.h>
#include "movie/movie.h"
#include "cd/cd_decls.h"

enum {
    CREDIT_ENTRY_HEADING = 0,
    CREDIT_ENTRY_ROLE = 1,
    CREDIT_ENTRY_PERSON = 2,
    CREDIT_ENTRY_AFFILIATION = 3,
    CREDIT_ENTRY_BANNER = 4,
    CREDIT_ENTRY_SUBTITLE = 5,
    CREDIT_ENTRY_COPYRIGHT = 6,
    CREDIT_ENTRY_SPACER = 8,
    CREDIT_ENTRY_END = 9
};

extern unsigned int g_gtend_movie_frame_count;
extern RECT k_gtend_clear_screen_rect;
extern void movie_request_stop(void);
extern char g_gtend_gpu_packet_pool[0x8000];
extern char g_gtend_ot_buffer[0x100];
extern int g_gtend_credits_color_subitem;
extern int g_gtend_cd_last_cmd_arg;
extern unsigned char g_gtend_cd_last_cmd_op;
extern Movie *g_gtend_active_movie_ctx_buf;
extern int g_gtend_gpu_pkt_buf_idx;
extern int g_gtend_gpu_pkt_limit;
extern struct Toc g_gtend_cd_toc_entries[104];
extern char g_gtend_movie_show_delay;
extern char g_gtend_movie_frame_ready;
extern Movie g_gtend_movie_work;
extern int g_gtend_credits_color_heading;
extern int g_gtend_credits_color_person;
extern int g_gtend_credits_color_role;
extern short k_gtend_movie_vram_coords[2][2];

#endif
