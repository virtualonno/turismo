#include "gt_config.h"
#include "gt_crt.h"
#include "player_pad.h"
#include "gtmenu_internal.h"

/* Clears a pad's buttons and gives every button the default auto-repeat. */

extern KeyRepeat g_gtmenu_key_repeat_default;
void pad_buttons_clear(PadState *pad);

void reset_pad_state(PadState *pad)
{
    int i;

    pad_buttons_clear(pad);
    pad->rep = 0;
    for (i = 0; i < 16; i++) {
        pad->key_repeat[i] = g_gtmenu_key_repeat_default;
    }
}

/* Clears the menu mouse state and sets its starting values. */

/* Its first words are a PadState's edge fields. */
typedef struct MouseState {
    unsigned short edge_mask;
    unsigned short held;
    unsigned short trig;
    unsigned short rel;
    unsigned char pointer_coords[4];
    short repeat_delay;
    unsigned char bounds_storage[14];
    unsigned char sensitivity_levels[3];
    unsigned char active_flag;
} MouseState;


void mouse_state_init(MouseState *state)
{
    crt_memset(state, 0, sizeof(MouseState));
    pad_buttons_clear((PadState *)state);
    state->repeat_delay = 15;
    state->sensitivity_levels[0] = 50;
    state->sensitivity_levels[1] = 50;
    state->sensitivity_levels[2] = 50;
    state->active_flag = 1;
}

extern unsigned char g_gtmenu_pad_latched_buf[];

unsigned char *pad_get_raw_buf(unsigned int port)
{
    unsigned char *p = g_gtmenu_pad_latched_buf + ((port >> 2) << 6);

    if ((p[1] & 0xf0) == 0x80) {
        p += ((port & 3) << 3) + 2;
    }
    return p;
}

/* Updates a pad's buttons from the buffer the pad was read into: edges, then auto-repeat.
   A neGcon's analog I, II and L count as pressed at 0x68 and over. */

void pad_buttons_update(PadState *pad, unsigned short buttons);
int pad_repeat_step(KeyRepeat *timer, int pressed);

void pad_update_buttons(PadState *pad, unsigned char *buf)
{
    PadState *p = pad;
#if GT_LOCALE_WEST
    int btn;
    int mask;
    int i;

    if (buf == 0 || buf[0] != 0) {
        goto disconnected;
    }
    {
        int raw = ~((PadPacket *)buf)->buttons;
        int type = buf[1] & 0xf0;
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
                PadPacket *pkt = (PadPacket *)buf;
                int a = pkt->analog[1];
                int b = pkt->analog[2];
                int c = pkt->analog[3];
                if (a >= 0x68) {
                    btn |= 0x4000;
                }
                if (b >= 0x68) {
                    btn |= 0x8000;
                }
                if (c >= 0x68) {
                    btn |= 0x0400;
                }
            }
            /* fallthrough */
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

    if (buf == 0 || buf[0] != 0) {
        btn = 0;
        pad_buttons_clear(pad);
        mask = 0;
    } else {
        unsigned int h = ((PadPacket *)buf)->buttons;
        int raw = ~h;
        btn = raw;
        if ((buf[1] & 0xf0) == PAD_TYPE_NEGCON) {
            PadPacket *pkt = (PadPacket *)buf;
            int a = pkt->analog[1];
            int b = pkt->analog[2];
            int c = pkt->analog[3];
            if (a >= 0x68) {
                btn = raw | 0x4000;
            }
            if (b >= 0x68) {
                btn |= 0x8000;
            }
            if (c >= 0x68) {
                btn |= 0x0400;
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
