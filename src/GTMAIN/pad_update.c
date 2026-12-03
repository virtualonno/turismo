#include "gt_crt.h"
#include "gtmain_internal.h"
#include "pad_mgr.h"

extern unsigned char g_gtmain_pad_snapshot_buf[];

int pad_update(void)
{
    PadMgr *state;
    unsigned int connected;
    int slot;
    int previous;
    int changed;
    unsigned char id;

    crt_memcpy((int)g_gtmain_pad_snapshot_buf, (int)g_gtmain_pad_dma_buf, 0x80);
    state = (PadMgr *)g_gtmain_pad_driver_state;
    crt_memset((int)state->type_count, 0, sizeof(state->type_count));
    connected = pad_poll_ports(state);
    previous = state->present;
    state->present = connected;
    changed = previous ^ connected;
    state->changed = changed;
    for (slot = 0; slot < 8; slot++) {
        id = 0;
        if ((1 << slot) & connected) {
            id = pad_raw_buffer(slot)[1];
            state->type_count[id >> 4] += 1;
        }
        state->type[slot] = id;
    }
    return changed;
}
