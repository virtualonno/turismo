#include <sys/types.h>
#include <libetc.h>
#include "gtend_internal.h"
#include "player_pad.h"
#include "gt_crt.h"
#include "pad_mgr.h"
#include <libapi.h>
#include "vsync_list.h"

void PadStopCom(void);

#if defined(VERSION_US) || defined(VERSION_EU)
enum {
    GTEND_SHUTDOWN_PAD_DISCON = 0,
    GTEND_SHUTDOWN_PAD_FIND_CTP1 = 2,
    GTEND_SHUTDOWN_PAD_STABLE = 6
};

int PadGetState(int port);

/* Whether one of the eight controller ports has settled: nothing connected, or a state libpad stays in. */
int pad_port_is_settled(int port)
{
    int tap = port & 4;

    port ^= tap;
    port |= tap << 2;
    switch (PadGetState(port)) {
    case GTEND_SHUTDOWN_PAD_DISCON:
    case GTEND_SHUTDOWN_PAD_FIND_CTP1:
    case GTEND_SHUTDOWN_PAD_STABLE:
        return 1;
    }
    return 0;
}
#endif

void pad_shutdown(void)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    int i;

    do {
        VSync(0);
        for (i = 0; i < 8; i++) {
            if (!pad_port_is_settled(i)) {
                break;
            }
        }
    } while (i != 8);
#endif
    PadStopCom();
}

extern int g_gtend_vsync_cb_initialized;
int vsync_list_shutdown(void)
{
    int ret;

    if (g_gtend_vsync_cb_initialized != 0) {
        g_gtend_vsync_cb_initialized = 0;
        VSyncCallback(0);
        ret = 0;
    } else {
        ret = -1;
    }
    return ret;
}

/* Clears a pad's buttons and gives every button the default auto-repeat. */


extern KeyRepeat g_gtend_pad_repeat_cfg;
void pad_buttons_clear();

void player_pad_reset(PadState *pad)
{
    int i;

    pad_buttons_clear(pad);
    pad->rep = 0;
    for (i = 0; i < 16; i++) {
        pad->key_repeat[i] = g_gtend_pad_repeat_cfg;
    }
}

unsigned char *pad_get_raw_packet(unsigned int port_slot)
{
    unsigned char *p = g_gtend_pad_packets[port_slot >> 2];

    if ((p[1] & 0xf0) == 0x80) {
        p += ((port_slot & 3) << 3) + 2;
    }
    return p;
}

/* Reads a pad's received packet into its button state: buttons held, their
   edges and auto-repeat. A neGcon (type 0x20) also presses Cross, Square and
   L1 when its I, II and L are pressed past 0x68. */


void pad_buttons_update(void *, unsigned short);
int pad_repeat_step(KeyRepeat *timer, int pressed);

void player_pad_decode(PadState *pad, PadPacket *packet)
{
    PadState *p = pad;
#if defined(VERSION_US) || defined(VERSION_EU)
    int btn;
    int mask;
    int i;

    if (packet == 0 || packet->status != 0) {
        goto disconnected;
    }
    {
        int raw = ~packet->buttons;
        int type = packet->type & 0xf0;
        btn = raw;
        switch (type) {
        case PAD_TYPE_MOUSE:
        case PAD_TYPE_JUSTIFIER:
        case PAD_TYPE_GUNCON:
        disconnected:
            pad_buttons_clear(pad);
            btn = 0;
            goto update_repeat;
        case PAD_TYPE_NEGCON:
            {
                int a = packet->analog[1];
                int b = packet->analog[2];
                int c = packet->analog[3];
                if (a >= PAD_NEGCON_PRESS_THRESH) {
                    btn |= PAD_BTN_CROSS;
                }
                if (b >= PAD_NEGCON_PRESS_THRESH) {
                    btn |= PAD_BTN_SQUARE;
                }
                if (c >= PAD_NEGCON_PRESS_THRESH) {
                    btn |= PAD_BTN_L1;
                }
            }
            break;
        }
    }
    pad_buttons_update(pad, btn);
update_repeat:
    mask = 0;
#else
    unsigned short btn;
    int mask;
    int i;

    if (packet == 0 || packet->status != 0) {
        btn = 0;
        pad_buttons_clear(pad);
        mask = 0;
    } else {
        unsigned int h = packet->buttons;
        int raw = ~h;
        btn = raw;
        if ((packet->type & 0xf0) == PAD_TYPE_NEGCON) {
            int a = packet->analog[1];
            int b = packet->analog[2];
            int c = packet->analog[3];
            if (a >= PAD_NEGCON_PRESS_THRESH) {
                btn = raw | PAD_BTN_CROSS;
            }
            if (b >= PAD_NEGCON_PRESS_THRESH) {
                btn |= PAD_BTN_SQUARE;
            }
            if (c >= PAD_NEGCON_PRESS_THRESH) {
                btn |= PAD_BTN_L1;
            }
        }
        pad_buttons_update(pad, btn);
        mask = 0;
    }
#endif
    for (i = 0; i < 16; i++) {
        int bit = 1 << i;
        mask |= bit & pad_repeat_step(&p->key_repeat[i], (unsigned short)(btn & bit));
    }
    p->rep = mask;
}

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
    state = &g_gtend_pad_mgr_buf;
    crt_memset((int)state->type_count, 0, sizeof(state->type_count));
    connected = pad_scan_ports(state);
    previous = state->present;
    state->present = connected;
    changed = previous ^ connected;
    state->changed = changed;
    for (slot = 0; slot < 8; slot++) {
        id = 0;
        if ((1 << slot) & connected) {
            id = pad_get_raw_packet(slot)[1];
            state->type_count[id >> 4] += 1;
        }
        state->type[slot] = id;
    }
    return changed;
}

/* Open a kernel event and enable it inside a critical section. */


int event_open_enable(int desc, int spec, int mode, int func)
{
    int event;

    EnterCriticalSection();
    event = OpenEvent(desc, spec, mode, func);
    if (event != -1) {
        EnableEvent(event);
    }
    ExitCriticalSection();
    return event;
}

/* Unlinks a routine from the vertical-blank list. */


extern CbNode *g_gtend_vsync_cb_list_head;

void vsync_list_remove(CbNode *node)
{
    CbNode *prev;
    CbNode *next;
    CbNode **link;

    EnterCriticalSection();
    prev = node->prev;
    next = node->next;
    link = &prev->next;
    if (prev == 0) {
        link = &g_gtend_vsync_cb_list_head;
    }
    *link = next;
    if (next != 0) {
        next->prev = prev;
    }
    ExitCriticalSection();
}

void event_disable_close(int event_desc)
{
    EnterCriticalSection();
    DisableEvent(event_desc);
    CloseEvent(event_desc);
    ExitCriticalSection();
}
