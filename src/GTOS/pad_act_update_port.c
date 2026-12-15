#include "pad_mgr.h"
#include "player_pad.h"
#include "gtos_internal.h"

/* Actuators of one pad slot: reads the slot's libpad state and sends the
   levels last asked for until the pad takes them. */

enum {
    GTOS_ACT_PAD_DISCON = 0,
    GTOS_ACT_PAD_FIND_CTP1 = 2,
    GTOS_ACT_PAD_STABLE = 6
};

extern unsigned char k_gtos_dualshock_act_align[8];
int PadGetState(int port);
int PadInfoAct(int port, int actuator, int request);
void PadSetAct(int port, unsigned char *values, int count);
int PadSetActAlign(int port, unsigned char *alignment);

int pad_act_update_port(PadMgr *mgr, int port, int idx)
{
    int bit = 1 << idx;
    ActSlot *slot = &mgr->slots[idx];
    int state;
    int act_cnt;

    /* PadGetState: 0 PadStateDiscon, 2 PadStateFindCTP1, 6 PadStateStable */
    state = (slot->state = PadGetState(port));
    act_cnt = slot->act_cnt;
    switch (state) {
    case GTOS_ACT_PAD_DISCON:
        bit = 0;
        act_cnt = 0;
        break;
    case GTOS_ACT_PAD_FIND_CTP1:
        act_cnt = 1;
        break;
    case GTOS_ACT_PAD_STABLE:
        act_cnt = PadInfoAct(port, -1, 0);
        break;
    }
    slot->act_cnt = act_cnt;
    if (slot->dirty != 0) {
        int first = slot->v0;
        int second = slot->v1;
        if (act_cnt == 1) {
            if (first == 0) {
                first = (second >= 97);
            }
            second = first;
            first = 64;
        }
        slot->buf[0] = first;
        slot->buf[1] = second;
        PadSetAct(port, slot->buf, 2);
        switch (state) {
        case GTOS_ACT_PAD_DISCON:
        case GTOS_ACT_PAD_FIND_CTP1:
            slot->dirty = 0;
            break;
        case GTOS_ACT_PAD_STABLE:
            if (PadSetActAlign(port, k_gtos_dualshock_act_align) != 0) {
                slot->dirty = 0;
            }
            break;
        }
    }
    return bit;
}

/* Actuator poll: every slot behind both ports, a multitap's four positions included. */

int pad_act_update_port(PadMgr *mgr, int port, int idx);

int pad_act_poll_all(PadMgr *mgr)
{
    unsigned int port;
    int present;
    int bufs;                   /* kept: as a pointer, the sum puts the base first in the addu */
    int one;
    int multitap;
    unsigned char *buf;
    int idx;
    int port_id;
    int tap;

    port = 0;
    present = 0;
    bufs = (int)g_pad_snapshot_buf;
    one = 1;
    multitap = PAD_TYPE_MULTITAP;
    do {
        mgr->slots[port].state = 0;
        buf = (unsigned char *)((port << 6) + bufs);
        if (buf[0] == 0) {
            present |= one << (port + 8);
            idx = port << 2;
            port_id = port << 4;
            if ((buf[1] & 0xf0) != multitap) {
                present |= pad_act_update_port(mgr, port_id, idx);
            } else {
                present |= one << (port + 10);
                tap = 0;
                do {
                    present |= pad_act_update_port(mgr, port_id, idx);
                    tap++;
                    idx++;
                    port_id++;
                } while (tap < 4);
            }
        }
        port++;
    } while (port < 2);
    return present;
}
