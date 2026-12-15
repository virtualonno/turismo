#include "player_pad.h"
#include "gtos_internal.h"

static PadState g_gtos_title_pad_state;

/* Resets the pad record. */

void player_pad_init(PadState *pad);

void reset_pad(void)
{
    player_pad_init(&g_gtos_title_pad_state);
}

void player_pad_update(PadState *pad, unsigned char *buf);

int read_pad0_state(void)
{
    int raw_buf;
    int pad_state;

    raw_buf = pad_raw_buffer(0);
    pad_state = (int)&g_gtos_title_pad_state;
    player_pad_update((PadState *)pad_state, (unsigned char *)raw_buf);
    return pad_state;
}
