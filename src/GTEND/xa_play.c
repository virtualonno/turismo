#include "gtend_internal.h"

int common_xa_poll_disc_ready(void) __asm__("cd_probe_poll");
int common_xa_check_status(int) __asm__("xa_poll_state");
void common_xa_set_cd_callbacks(void) __asm__("xa_install_callbacks");
int common_xa_send_filter(void) __asm__("xa_start_filter");
#include "common_xa_play.inl"

void xa_play(void)
{
    common_xa_play_body(
        &g_gtend_cd_pending_req,
        &g_gtend_cd_cmd_state,
        &g_gtend_xa_current_lba,
        &g_gtend_xa_start_lba);
}
