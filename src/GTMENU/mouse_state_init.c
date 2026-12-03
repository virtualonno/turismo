/* Clears the menu mouse state and sets its starting values. */
#include "player_pad.h"
#include "gt_crt.h"
#include "gtmenu_internal.h"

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

void pad_clear_edges(PadState *);

void mouse_state_init(MouseState *state)
{
    crt_memset(state, 0, sizeof(MouseState));
    pad_clear_edges((PadState *)state);
    state->repeat_delay = 15;
    state->sensitivity_levels[0] = 50;
    state->sensitivity_levels[1] = 50;
    state->sensitivity_levels[2] = 50;
    state->active_flag = 1;
}
