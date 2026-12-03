/* XA streaming: play the set range from its start, restarting a stream already running. */
int xa_can_start(int state);
long EnterCriticalSection(void);
void ExitCriticalSection(void);

static __inline__ void common_xa_play_body(
    unsigned char *pending_req,
    unsigned char *cmd_state,
    int *cur_sector,
    const int *start_sector)
{
    int state;

    if (common_xa_poll_disc_ready() != 0) {
        return;
    }
    EnterCriticalSection();
    state = *cmd_state;
    *cur_sector = *start_sector;
    if (xa_can_start(state) != 0) {
        int req;
        if (state == 0) {
            common_xa_set_cd_callbacks();
            common_xa_send_filter();
            req = 0;
        } else {
            common_xa_check_status(1);
            req = 1;
        }
        *pending_req = req;
    }
    ExitCriticalSection();
}
