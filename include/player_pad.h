#ifndef PLAYER_PAD_H
#define PLAYER_PAD_H

/* Pad types: the high nibble of the type byte a pad answers with. */
#define PAD_TYPE_MOUSE      0x10
#define PAD_TYPE_NEGCON     0x20
#define PAD_TYPE_JUSTIFIER  0x30
#define PAD_TYPE_DIGITAL    0x40
#define PAD_TYPE_GUNCON     0x60
#define PAD_TYPE_MULTITAP   0x80

/* Received button-word masks (active-high after inverting wire bits) and
 * inclusive analog press threshold used for neGcon I/II/L buttons. */
#define PAD_BTN_L1              0x0400
#define PAD_BTN_CROSS           0x4000
#define PAD_BTN_SQUARE          0x8000
#define PAD_NEGCON_PRESS_THRESH 0x68

/* A pad's answer as libpad receives it. */
typedef struct PadPacket {
    unsigned char status;       /* 0: a pad answered */
    unsigned char type;         /* PAD_TYPE_* in the high nibble */
    unsigned short buttons;     /* one bit per button, 0 while pressed */
    unsigned char analog[4];    /* neGcon: twist, I, II, L */
} PadPacket;

/* Auto-repeat for one button: fires after delay frames held, then every
 * repeat frames. */
typedef struct KeyRepeat {
    unsigned char delay;
    unsigned char repeat;
    unsigned short count;
} KeyRepeat;

/* A pad's own buttons, one bit each, with the edges and auto-repeat
 * worked out each frame. */
typedef struct PadState {
    unsigned short edge_mask;   /* edges are reported only for these bits */
    unsigned short held;
    unsigned short trig;        /* down this frame and not the last */
    unsigned short rel;         /* up this frame and down the last */
    unsigned short rep;         /* auto-repeat fired this frame */
    KeyRepeat key_repeat[16];
} PadState;

/* A pad as the race reads it each frame: the port it is read from, the
 * pad's own buttons, and the controls the pad configuration maps them to. */
typedef struct PlayerPad {
    short port;                 /* -1: no port */
    unsigned char connected;
    unsigned char type;         /* high nibble of the received type byte */
    PadState raw;
    unsigned short pressed;     /* controls down this frame and not the last */
    unsigned short buttons;
    unsigned char analog;       /* bit 0: steer, 1: throttle, 2: brake are analog; 3: type 0x20 */
    signed char steer;
    unsigned char throttle;
    unsigned char brake;
    unsigned char pad_0[10];
} PlayerPad;

extern KeyRepeat g_key_repeat_default;
extern void player_pad_init(PadState *pad);
extern void player_pad_update(PadState *pad, unsigned char *buf);

#endif
