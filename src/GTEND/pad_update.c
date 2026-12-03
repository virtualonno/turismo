#include "gt_crt.h"
#include "gtend_internal.h"
#include "pad_mgr.h"

int pad_scan_ports(PadMgr *mgr);

int pad_update(void)
{
    PadMgr *state;
    unsigned int connected;
    int slot;
    int previous;
    int changed;
    unsigned char id;

    crt_memcpy((int)g_gtend_pad_packets, (int)g_gtend_pad_dma_bufs, 0x80);
    state = (PadMgr *)g_gtend_pad_mgr_buf;
    crt_memset((int)state->type_count, 0, sizeof(state->type_count));
    connected = pad_scan_ports(state);
    previous = state->connected;
    state->connected = connected;
    changed = previous ^ connected;
    state->changed = changed;
    for (slot = 0; slot < 8; slot++) {
        id = 0;
        if ((1 << slot) & connected) {
            id = pad_get_raw_packet(slot)[1];
            state->type_count[id >> 4] += 1;
        }
        state->id[slot] = id;
    }
    return changed;
}
