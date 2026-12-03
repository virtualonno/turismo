#include "pad_mgr.h"

enum {
    GTEND_ACT_PAD_DISCON = 0,
    GTEND_ACT_PAD_FIND_CTP1 = 2,
    GTEND_ACT_PAD_STABLE = 6
};

extern unsigned char k_gtend_pad_act_align[];
int PadGetState(int);
int PadInfoAct(int, int, int);
void PadSetAct(int, unsigned char *, int);
int PadSetActAlign(int, unsigned char *);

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
