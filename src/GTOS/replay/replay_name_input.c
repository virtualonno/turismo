#include "../gtos_internal.h"

enum {
    REPLAY_NAME_KB_CANCEL = -2,
    REPLAY_NAME_KB_ACTIVE = -1,
    REPLAY_NAME_KB_DONE = 0
};

int replay_name_input(unsigned short *buttons)
{
    int r = REPLAY_NAME_KB_ACTIVE;
    switch (keyboard_input_update((struct KbState *)g_gtos_mc_osk_edit_state, (int)buttons)) {
    case REPLAY_NAME_KB_CANCEL:
        r = REPLAY_NAME_KB_CANCEL;
        break;
    case REPLAY_NAME_KB_DONE:
        g_gtos_replay_list_dirty = 1;
        r = REPLAY_NAME_KB_DONE;
        break;
    }
    return r;
}
