#include "input/pad_mgr.h"
#include "../gtend_internal.h"
#include "input/input_decls.h"

enum {
    GTEND_ACT_PAD_DISCON = 0,
    GTEND_ACT_PAD_FIND_CTP1 = 2,
    GTEND_ACT_PAD_STABLE = 6
};


int pad_poll_actuator(PadMgr *mgr, int port, int idx)
{
    int bit = 1 << idx;
    ActSlot *slot = &mgr->slots[idx];
    int state;
    int act_cnt;

    state = (slot->state = PadGetState(port));
    act_cnt = slot->act_cnt;
    switch (state) {
    case GTEND_ACT_PAD_DISCON:
        bit = 0;
        act_cnt = 0;
        break;
    case GTEND_ACT_PAD_FIND_CTP1:
        act_cnt = 1;
        break;
    case GTEND_ACT_PAD_STABLE:
        act_cnt = PadInfoAct(port, -1, 0);
        break;
    }
    slot->act_cnt = act_cnt;
    if (slot->dirty != 0) {
        int a = slot->v0;
        int b = slot->v1;
        if (act_cnt == 1) {
            if (a == 0) {
                a = (b >= 97);
            }
            b = a;
            a = 64;
        }
        slot->buf[0] = a;
        slot->buf[1] = b;
        PadSetAct(port, slot->buf, 2);
        switch (state) {
        case GTEND_ACT_PAD_DISCON:
        case GTEND_ACT_PAD_FIND_CTP1:
            slot->dirty = 0;
            break;
        case GTEND_ACT_PAD_STABLE:
            if (PadSetActAlign(port, k_gtend_pad_act_align) != 0) {
                slot->dirty = 0;
            }
            break;
        }
    }
    return bit;
}

/* Finds the pads on both ports, a multitap's four or a single pad, and polls
   each one's actuator. Returns the slot bits plus bit 8 + port for a port
   with a pad and bit 10 + port for a multitap. */


int pad_scan_ports(PadMgr *mgr)
{
    int mask;
    unsigned int i;
    unsigned char *base;
    int c1;
    int c80;
    int j;
    int port;
    int slot;

    i = 0;
    mask = 0;
    do {
        unsigned char *p;
        mgr->slots[i].state = 0;
        p = g_gtend_pad_packets[i];
        if (p[0] == 0) {
            mask |= 1 << (i + 8);
            slot = i << 2;
            port = i << 4;
            if ((p[1] & 0xf0) != 0x80) {
                mask |= pad_poll_actuator(mgr, port, slot);
            } else {
                mask |= 1 << (i + 10);
                for (j = 0; j < 4; j++, slot++, port++) {
                    mask |= pad_poll_actuator(mgr, port, slot);
                }
            }
        }
        i++;
    } while (i < 2);
    return mask;
}
