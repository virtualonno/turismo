/* Resets the pad record. */
#include "gtos_internal.h"
#include "player_pad.h"

void player_pad_init(PadState *pad);

void reset_pad(void)
{
    player_pad_init(g_gtos_title_pad_state);
}
