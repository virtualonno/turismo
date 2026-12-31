#ifndef GT_SYSTEM_DECLS_H
#define GT_SYSTEM_DECLS_H

#include <sys/types.h>
#include "gt_ui_manifests.h"
#include "cd/cd_decls.h"
#include "system/gtos_state.h"

typedef int ExecImage(u_long *src, u_long stack);
struct PadConfig;
typedef struct VSyncNode {
    struct VSyncNode *prev;
    struct VSyncNode *next;
    void (*fn)(void);
    unsigned int prio;
} VSyncNode;

extern void (*__CTOR_LIST__[2])(void);
extern void __do_global_ctors(void);
extern char g_boot_gtzip_unpack_buf_data[BOOT_GTZIP_UNPACK_BUF_SIZE];
/* The loader runs from a stack copy while the new image replaces it. */
extern ExecImage exec_image;
extern void crt_exit(int status);
extern char g_boot_prim_buf_0[0x8000];
extern char g_boot_prim_buf_1[0x8000];
extern unsigned long long __udivmoddi4(unsigned long long n, unsigned long long d, unsigned long long *rp);
extern int g_boot_prim_buf_end;
extern struct Toc g_boot_cd_toc_entries[104];
extern void pad_config_init_default(struct PadConfig *cfg);
extern int system_data_load(char *path, unsigned char *buf, int size);
extern unsigned short g_gtos_mc_event_mask;
extern VSyncNode *g_gtos_vsync_cb_head;
extern unsigned short g_gtmenu_mc_event_bits;
extern int g_gtmenu_vsync_installed;
extern int vsync_mgr_init(int mode);
/* A routine called every vertical blank, kept in a list ordered by ascending prio. */
extern unsigned short g_gtmain_mc_event_flags;
extern int vsync_system_init(int mode);


int fmt_vformat(int (*putc_fn)(int), char *fmt, char *ap);
void gtosExit(struct GtosSpuState *state);
void gtosInit(GtosSpuState *state);
void mc_events_open(void);
void mc_select_port(int port);
void vsync_cb_register(struct VSyncNode *node);
extern int vsync_list_init(int mode);
int xa_can_start(int state);

#endif
