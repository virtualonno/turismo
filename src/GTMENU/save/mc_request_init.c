#include <sys/file.h>
#include "../mc_request.h"
#include "gt_crt.h"
#include "../gtmenu_internal.h"
#include "memcard/memcard_decls.h"
/* Memory card request initialization. */

void mc_request_init(MemoryCardRequest *req)
{
    crt_memset(req, 0, sizeof(MemoryCardRequest));
}

/* Return a memory card request to its idle state. */

void mc_request_clear_state(MemoryCardRequest *req)
{
    MemoryCardRequest *mc = req;

    mc->state = MC_REQUEST_IDLE;
}

/* Queue a check of the memory card on the given channel. */

void mc_request_queue_check(MemoryCardRequest *req, int channel)
{
    MemoryCardRequest *mc = req;

    mc->channel = channel;
    mc->state = MC_REQUEST_CHECK;
}

/* Memory card request polling. */

int mc_request_poll(MemoryCardRequest *req)
{
    MemoryCardRequest *mc = req;
    int state = mc->state;
    unsigned short status = 0;

    switch (state) {
    case MC_REQUEST_IDLE:
        break;
    case MC_REQUEST_CHECK:
        mc_select_port(mc->channel);
        state = MC_REQUEST_WAIT_CHECK;
        /* fall through */
    case MC_REQUEST_WAIT_CHECK:
    case MC_REQUEST_WAIT_READ:
    case MC_REQUEST_WAIT_WRITE:
        mc_poll_state_gtmenu();
        status = g_mc_port_state;
        break;
    }
    mc->state = state;
    mc->status = status;
    return status;
}

/* File presence on the selected memory card. */


int mc_file_exists(MemoryCardRequest *req, const char *name)
{
    int found;

    if (mc_open_file_gtmenu((int)name, O_RDONLY | O_NOWAIT) != -1) {
        mc_close_file();
        found = 1;
    } else {
        found = 0;
    }
    return found;
}


int mc_request_read(MemoryCardRequest *mc, const char *name, unsigned char *buf, int blocks)
{
    short status;

    status = mc_wait_idle_gtmenu();
    mc->status = status;
    if (status != 1) {
        return 2;
    }
    if (mc_start_read_blocks(name, buf, 0, blocks << 6) == 0) {
        return 1;
    }
    mc->state = MC_REQUEST_WAIT_READ;
    return 0;
}


int mc_request_write(MemoryCardRequest *mc, const char *name, unsigned char *buf, int blocks)
{
    short status;
    int sectors;

    status = mc_wait_idle_gtmenu();
    mc->status = status;
    sectors = blocks << 6;
    if (status != 1) {
        return 2;
    }
    if (mc_start_write_blocks(name, buf, 0, sectors) == 0) {
        if (mc_create_save_file(name, blocks) == 0) {
            return 3;
        }
        if (mc_start_write_blocks(name, buf, 0, sectors) == 0) {
            return 2;
        }
    }
    mc->state = MC_REQUEST_WAIT_WRITE;
    return 0;
}

void mc_request_finish(MemoryCardRequest *req)
{
    mc_wait_idle_gtmenu();
    mc_request_clear_state(req);
}
