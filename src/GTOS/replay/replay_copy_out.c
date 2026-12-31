/* Copies the held replays end to end into a save buffer. */
#include "race/game_mode.h"
#include "../replay.h"
#include "gt_crt.h"
#include "../gtos_internal.h"

void replay_copy_out(char *buf)
{
    Replay *first = &replays[0];
    int size = replay_size(first);
    crt_memcpy(buf, first, size);
    if (first->mode == GAME_MODE_2P_BATTLE) {
        int second_size = replay_size(&replays[1]);
        crt_memcpy(buf + size, &replays[1], second_size);
    }
}
