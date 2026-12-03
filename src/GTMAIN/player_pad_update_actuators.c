#include "pad_mgr.h"
#include "gtmain_internal.h"
#include "player_pad.h"

enum {
    PAD_STATE_DISCON = 0,
    PAD_STATE_FIND_CTP1 = 2,
    PAD_STATE_STABLE = 6
};

extern unsigned short k_gtmain_dualshock_act_align_0;
int PadGetState(int port);
int PadInfoAct(int port, int actuator, int request);
void PadSetAct(int port, unsigned char *values, int count);
int PadSetActAlign(int port, unsigned char *alignment);

int player_pad_update_actuators(PadMgr *mgr, int port, int idx)
{
    int bit = 1 << idx;
    ActSlot *slot = &mgr->slots[idx];
    int state;
    int act_cnt;

    state = (slot->state = PadGetState(port));
    act_cnt = slot->act_cnt;
    switch (state) {
    case PAD_STATE_DISCON:
        bit = 0;
        act_cnt = 0;
        break;
    case PAD_STATE_FIND_CTP1:
        act_cnt = 1;
        break;
    case PAD_STATE_STABLE:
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
        case PAD_STATE_DISCON:
        case PAD_STATE_FIND_CTP1:
            slot->dirty = 0;
            break;
        case PAD_STATE_STABLE:
            if (PadSetActAlign(port, (unsigned char *)&k_gtmain_dualshock_act_align_0) != 0) {
                slot->dirty = 0;
            }
            break;
        }
    }
    return bit;
}

/* Polls both pad ports: refreshes each connected pad's actuators (all four on
 * a multitap) and returns the connected and multitap bits. */

extern unsigned char g_pad_snapshot_buf[];
int player_pad_update_actuators(PadMgr *mgr, int port, int idx);

/* do-while loop form preserves GCC 2.7.2 induction and register allocation */
int pad_poll_ports(int state)
{
    unsigned int port;
    int connected;
    int snapshot;
    int one;
    int multitap_id;
    PadPacket *buf;
    int slot;
    int chan;
    int i;

    port = 0;
    connected = 0;
    snapshot = (int)g_pad_snapshot_buf;
    one = 1;
    multitap_id = 0x80;
    do {
        ((PadMgr *)(state + (port << 3)))->slots[0].state = 0;
        buf = (PadPacket *)((port << 6) + snapshot);
        if (buf->status == 0) {
            connected |= one << (port + 8);
            slot = port << 2;
            chan = port << 4;
            if ((buf->type & 0xf0) != multitap_id) {
                connected |= player_pad_update_actuators(state, chan, slot);
            } else {
                connected |= one << (port + 10);
                i = 0;
                do {
                    connected = connected | player_pad_update_actuators(state, chan, slot);
                    ++i;
                    ++slot;
                    ++chan;
                } while ((unsigned char)(i < 4) != 0);
            }
        }
        ++port;
    } while ((unsigned char)((unsigned int)port < 2) != 0);
    return connected;
}
