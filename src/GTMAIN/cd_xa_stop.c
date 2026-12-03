#include <sys/types.h>
#include <libcd.h>
#include <libetc.h>
#include "gtmain_internal.h"

/* The next entry of a shuffled play order; at its end the order is shuffled again. */
typedef struct Shuffle {
    unsigned char pos;
    unsigned char count;
    unsigned char order[1];
} Shuffle;

void fill_random_order(unsigned char *order, int count);

unsigned char shuffle_next(Shuffle *shuffle)
{
    int pos = shuffle->pos + 1;
    if (pos == shuffle->count) {
        fill_random_order(shuffle->order, pos);
        pos = 0;
    }
    shuffle->pos = pos;
    return shuffle->order[pos];
}

/* CD: set the drive mode byte, sending CdlSetmode only when the speed bit changes. */

void cd_set_drive_mode(u_char mode)
{
    u_char old = cd_mode[0];

    cd_mode[0] = mode;
    if ((old ^ mode) & CdlModeSpeed) {
        CdControl(CdlSetmode, cd_mode, 0);
        VSync(0);
        VSync(3);
    }
}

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
