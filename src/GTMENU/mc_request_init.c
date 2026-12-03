#include <sys/file.h>
#include "mc_request.h"
#include "gt_crt.h"
#include "gtmenu_internal.h"
/* Memory card request initialization. */

void mc_request_init(void *req)
{
    crt_memset(req, 0, sizeof(MemoryCardRequest));
}

/* Return a memory card request to its idle state. */

void mc_request_clear_state(void *req)
{
    MemoryCardRequest *mc = req;

    mc->state = MC_REQUEST_IDLE;
}

/* Queue a check of the memory card on the given channel. */

void mc_request_queue_check(void *req, int channel)
{
    MemoryCardRequest *mc = req;

    mc->channel = channel;
    mc->state = MC_REQUEST_CHECK;
}

/* Memory card request polling. */

void mc_select_port(int);
/* prototype kept ahead of mc_request_poll to preserve declaration order */
int mc_poll_state_gtmenu(void);

int mc_request_poll(void *req)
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

int mc_open_file_gtmenu(int, int);
int mc_close_file(void);

int mc_file_exists(void *req, const char *name)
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

int mc_wait_idle_gtmenu(void);
int mc_read_blocks(int filename, int buf, int start_block, int block_count);

int mc_request_read(MemoryCardRequest *mc, const char *name, void *buf, int blocks)
{
    short status;

    status = mc_wait_idle_gtmenu();
    mc->status = status;
    if (status != 1) {
        return 2;
    }
    if (mc_read_blocks(name, buf, 0, blocks << 6) == 0) {
        return 1;
    }
    mc->state = MC_REQUEST_WAIT_READ;
    return 0;
}

int mc_write_blocks(int filename, int buf, int start_block, int block_count);
int mc_create_save_file(const char *name, int blocks);

int mc_request_write(MemoryCardRequest *mc, const char *name, void *buf, int blocks)
{
    short status;
    int sectors;

    status = mc_wait_idle_gtmenu();
    mc->status = status;
    sectors = blocks << 6;
    if (status != 1) {
        return 2;
    }
    if (mc_write_blocks(name, buf, 0, sectors) == 0) {
        if (mc_create_save_file(name, blocks) == 0) {
            return 3;
        }
        if (mc_write_blocks(name, buf, 0, sectors) == 0) {
            return 2;
        }
    }
    mc->state = MC_REQUEST_WAIT_WRITE;
    return 0;
}

void mc_request_finish(void *req)
{
    mc_wait_idle_gtmenu();
    mc_request_clear_state(req);
}
