#ifndef GT_INPUT_DECLS_H
#define GT_INPUT_DECLS_H

#include "input/player_pad.h"

struct GTScreenDescriptor;
struct PadConfig;
enum {
    PAD_ACTION_REAR_VIEW = 0,
    PAD_ACTION_VIEW_CHANGE = 1,
    PAD_ACTION_STEER = 2,
    PAD_ACTION_ACCEL = 3,
    PAD_ACTION_BRAKE = 4,
    PAD_ACTION_REVERSE = 5,
    PAD_ACTION_SHIFT_UP = 6,
    PAD_ACTION_SHIFT_DOWN = 7,
    PAD_ACTION_SIDE_BRAKE = 8
};
typedef struct {
    unsigned char state;
    unsigned char act_cnt;
    unsigned char dirty;
    unsigned char v0;
    unsigned char v1;
    unsigned char buf[2];
    unsigned char pad_0[1];
} ActSlot;

extern KeyRepeat g_gtmenu_key_repeat_default;
extern void menu_dispatch_frame(void);
extern struct GTScreenDescriptor k_gtos_demo_replay_screen_desc;
extern int negcon_calib_update(int sel, PadState *primary_input, PadState *secondary_input, int slot, struct PadConfig *profile);
/* One controller slot's actuator (vibration) state. */
extern void pad_buttons_clear(PadState *pad);
extern void pad_buttons_update(PadState *pad, unsigned short buttons);
extern int pad_repeat_step(KeyRepeat *timer, int pressed);
extern void player_pad_decode(PadState *pad, PadPacket *packet);
extern void player_pad_reset(PadState *pad);
extern void pad_update_buttons(PadState *pad, unsigned char *buf);
extern void reset_pad_state(PadState *pad);
extern void pad_set_actuator(int port, int small_motor, int large_motor);
extern KeyRepeat g_gtend_pad_repeat_cfg;
extern int g_gtend_vsync_cb_initialized;
extern int g_vsync_list_initialized;
extern unsigned char k_gtend_pad_act_align[8];


extern int PadGetState(int port);
extern int PadInfoAct(int port, int actuator, int request);
extern void PadSetAct(int port, unsigned char *values, int count);
extern int PadSetActAlign(int port, unsigned char *alignment);
extern void PadStartCom(void);
extern void PadStopCom(void);
extern int pad_port_settled(int port);

#endif
