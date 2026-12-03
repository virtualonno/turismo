#include "gtmain_internal.h"

extern unsigned char g_gtmain_xa_pending_request;
int common_xa_poll_disc_ready(void) __asm__("cd_poll_disc_ready");
int common_xa_check_status(int) __asm__("cd_check_xa_status");
void common_xa_set_cd_callbacks(void) __asm__("xa_set_cd_callbacks");
int common_xa_send_filter(void) __asm__("xa_send_filter");
#include "common_xa_play.inl"

void xa_play(void)
{
    common_xa_play_body(
        &g_gtmain_xa_pending_request,
        &g_gtmain_cd_active_cmd_state,
        &g_gtmain_xa_cur_sector,
        &g_gtmain_xa_start_sector);
}
