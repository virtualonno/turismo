/* The CD driver's state, and the routine that returns the drive to its idle callbacks. */
#include "gt_config.h"
#include "cd_read_async.h"
#include <sys/types.h>
#include <libcd.h>
#include "../gtmenu_internal.h"

int (*g_gtmenu_cd_sector_cb)(void) = cd_read_default_sector_cb;
static unsigned short g_gtmenu_cd_init_volume = 0x7fff;
unsigned char g_gtmenu_cd_last_intr_status = 0;
unsigned char g_gtmenu_cd_pending_cmd = 0;
unsigned char g_cd_lz_abort = 0;
unsigned char g_gtmenu_cd_error_state = 4;
unsigned char g_gtmenu_cd_active_op = 0;
unsigned char g_gtmenu_cd_probe_fsm_state = 1;
unsigned char g_gtmenu_cd_disc_ready_state = 0;
unsigned char g_gtmenu_cd_mode_param[4] __attribute__((aligned(4))) = { 0, 0, 0, 0 };
int g_gtmenu_exec_stack_top = 0x801fff00;

int cd_set_idle_callbacks(void)
{
    CdSyncCallback((int)cd_idle_sync_cb);
    CdReadyCallback(0);
    g_gtmenu_cd_active_op = 0;
    return 0;
}
