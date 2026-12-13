#include "gt_crt.h"
#include "pad_mgr.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libetc.h>
#include "vsync_hook.h"
#include "boot_internal.h"
#include "player_pad.h"

extern unsigned int g_boot_pad_mgr_state[25];
extern char g_boot_pad_dma_buf[0x80];
void PadInitDirect(unsigned char *port1, unsigned char *port2);
void PadStartCom(void);

void pad_init_direct(void)
{
    crt_memset((int)g_boot_pad_mgr_state, 0, 0x60);
    PadInitDirect(((PadDmaBuffers *)g_boot_pad_dma_buf)->port[0], ((PadDmaBuffers *)g_boot_pad_dma_buf)->port[1]);
    PadStartCom();
}

/* VSync hooks: starts an empty hook list and installs vsync_dispatch as the VSync callback. */

struct VSyncNode *g_boot_vsync_list_head = 0;
int g_boot_vsync_inited = 0;

int vsync_init(int mode)
{
    if (g_boot_vsync_inited != 0) {
        return -1;
    }
    g_boot_vsync_inited = 1;
    g_boot_session_vsync_ticks = 0;
    g_boot_global_vsync_ticks = 0;
    ResetGraph(mode);
    g_boot_vsync_list_head = 0;
    VSyncCallback(vsync_dispatch);
    return 0;
}

#if defined(VERSION_US) || defined(VERSION_EU)
enum {
    BOOT_PAD_STATE_DISCON = 0,
    BOOT_PAD_STATE_FIND_CTP1 = 2,
    BOOT_PAD_STATE_STABLE = 6
};

int PadGetState(int port);

int pad_port_settled(int port)
{
    int bit = port & 4;

    switch (PadGetState((port ^ bit) | (bit << 2))) {
    case BOOT_PAD_STATE_DISCON:
    case BOOT_PAD_STATE_FIND_CTP1:
    case BOOT_PAD_STATE_STABLE:
        return 1;
    default:
        return 0;
    }
}
#endif

void PadStopCom(void);
#if defined(VERSION_US) || defined(VERSION_EU)
int pad_port_settled(int port);
#endif

void pad_shutdown(void)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    int i;

    do {
        VSync(0);
        for (i = 0; i < 8; i++) {
            if (!pad_port_settled(i)) {
                break;
            }
        }
    } while (i != 8);
#endif
    PadStopCom();
}

extern int g_boot_vsync_inited;

int vsync_shutdown(void)
{
    int ret;

    if (g_boot_vsync_inited != 0) {
        g_boot_vsync_inited = 0;
        VSyncCallback(0);
        ret = 0;
    } else {
        ret = -1;
    }
    return ret;
}

/* Clears a pad's buttons and gives every button the default auto-repeat. */

KeyRepeat g_boot_key_repeat_default = { 30, 10, 0 };
void pad_buttons_clear();

void pad_state_reset(PadState *pad)
{
    int i;

    pad_buttons_clear(pad);
    pad->rep = 0;
    for (i = 0; i < 16; i++) {
        pad->key_repeat[i] = g_boot_key_repeat_default;
    }
}

extern unsigned char g_boot_pad_poll_buf[0x80];

unsigned char *pad_get_packet(unsigned int port_slot)
{
    unsigned char *p = g_boot_pad_poll_buf + ((port_slot >> 2) << 6);

    if ((p[1] & 0xf0) == 0x80) {
        p += ((port_slot & 3) << 3) + 2;
    }
    return p;
}

/* Pad: turns a pad's answer into its buttons, edges and auto-repeat for the frame. */

void pad_buttons_update(PadState *pad, unsigned short buttons);
int pad_repeat_step(KeyRepeat *timer, int pressed);

void pad_decode_packet(PadState *pad, PadPacket *packet)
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
            break;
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
        default:
            pad_buttons_update(pad, btn);
            break;
        }
    }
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

/* VSync hooks: runs every hook in list order and counts the frame. */

void vsync_dispatch(void)
{
    struct VSyncNode *node = g_boot_vsync_list_head;

    while (node != 0) {
        struct VSyncNode *next = node->next;
        if (node->fn != 0) {
            node->fn();
        }
        node = next;
    }
    g_boot_session_vsync_ticks++;
    g_boot_global_vsync_ticks++;
}

/* The game state's check word: a byte sum in the high half, a CRC (polynomial 0x11021) in the low. */

unsigned int state_checksum(unsigned char *data, unsigned int size)
{
    unsigned int sum = 0xaaaa;
    unsigned int crc = 0x3770;
    unsigned int i;

    for (i = 0; i < size; i++) {
        unsigned int b = data[i];
        unsigned int j;

        sum += b;
        sum ^= b << 8;
        for (j = 0; j < 8; j++) {
            crc <<= 1;
            if (crc & 0x10000) {
                crc ^= 0x11021;
            }
            crc |= (b >> 7) & 1;
            b <<= 1;
        }
    }
    return (crc & 0xffff) | (sum << 16);
}
