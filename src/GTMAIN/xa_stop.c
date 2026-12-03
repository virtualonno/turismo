/* XA streaming: ask the stream to stop and, when WAIT is set, wait until the drive is idle. */
int cd_check_xa_status(int issue_poll);
void xa_request_stop();

void xa_stop(int wait)
{
    xa_request_stop();
    if (wait != 0) {
        do {
        } while (cd_check_xa_status(0) != 0);
    }
}

/* XA streaming: poll the stream; 0 once the drive is idle. */
int xa_poll(void)
{
    return cd_check_xa_status(1);
}
