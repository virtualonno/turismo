#include "pad_mgr.h"
#include "player_pad.h"
#include "gtmenu_pad_poll_actuator.h"

static unsigned char k_gtmenu_pad_act_align[6] = { 0, 1, 0xff, 0xff, 0xff, 0xff };
KeyRepeat g_gtmenu_key_repeat_default = { 30, 10, 0 };
int PadGetState(int port);
int PadInfoAct(int port, int actuator, int request);
void PadSetAct(int port, unsigned char *values, int count);
int PadSetActAlign(int port, unsigned char *alignment);

enum {
    PAD_ACT_STATE_DISCON = 0,
    PAD_ACT_STATE_FIND_CTP1 = 2,
    PAD_ACT_STATE_STABLE = 6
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
    case PAD_ACT_STATE_DISCON:
        bit = 0;
        act_cnt = 0;
        break;
    case PAD_ACT_STATE_FIND_CTP1:
        act_cnt = 1;
        break;
    case PAD_ACT_STATE_STABLE:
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
        case PAD_ACT_STATE_DISCON:
        case PAD_ACT_STATE_FIND_CTP1:
            slot->dirty = 0;
            break;
        case PAD_ACT_STATE_STABLE:
            if (PadSetActAlign(port, k_gtmenu_pad_act_align) != 0) {
                slot->dirty = 0;
            }
            break;
        }
    }
    return bit;
}

/* Polls the pads on both ports, each slot of a multitap in turn. Returns the
 * present bits of PadMgr. */

extern unsigned char g_gtmenu_pad_latched_buf[];
int pad_poll_actuator(PadMgr *, int, int);

int pad_scan_ports(PadMgr *mgr)
{
    unsigned int port;
    int present;
    unsigned char *latched;
    int one;
    int multitap;
    unsigned char *rx;
    int pad_port;
    int slot;
    int tap;

    port = 0;
    present = 0;
    latched = (unsigned char *)g_gtmenu_pad_latched_buf;
    one = 1;
    multitap = 0x80;
    do {
        mgr->slots[port].state = 0;
        rx = (unsigned char *)((port << 6) + (int)latched);
        if (rx[0] == 0) {
            present |= one << (port + 8);
            slot = port << 2;
            pad_port = port << 4;
            if ((rx[1] & 0xf0) != multitap) {
                present |= pad_poll_actuator(mgr, pad_port, slot);
            } else {
                present |= one << (port + 10);
                for (tap = 0; tap < 4; tap++, slot++, pad_port++) {
                    present |= pad_poll_actuator(mgr, pad_port, slot);
                }
            }
        }
        port++;
    } while (port < 2);
    return present;
}
