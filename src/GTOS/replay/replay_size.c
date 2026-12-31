#include "../replay.h"
#include "race/game_mode.h"
#include "gt_crt.h"
#include "../gtos_internal.h"

int replay_size(Replay *replay)
{
    return replay->length + 0x356 & -4;
}

/* Size of the held replays as saved: player 2's follows in a 2P battle. */

int replay_total_size(void)
{
    int first;
    int second;

    first = replay_size(&replays[0]);
    second = 0;
    if (replays[0].mode == GAME_MODE_2P_BATTLE) {
        second = replay_size(&replays[1]);
    }
    return first + second;
}

/* Clears a held replay and copies a loaded one into it. */

void replay_copy_in(Replay *replay, char *src, int size)
{
    crt_memset(replay, 0, sizeof(Replay));
    crt_memcpy(replay, src, size);
}

/* Loads a replay file's first replay into the ghost (player 2) slot. */

void load_as_ghost(char *data, int unused_size)
{
    int size;

    size = replay_size((Replay *)data);
    replay_copy_in(&ghost_replay, data, size);
    on_ghost_loaded_noop();
}

/* Loads a replay file's replays into the held slots, both for a 2P battle. */

void load_as_replay(char *data, int unused_size)
{
    int size = replay_size((Replay *)data);
    replay_copy_in(&replays[0], data, size);
    if (((Replay *)data)->mode == GAME_MODE_2P_BATTLE) {
        data += size;
        replay_copy_in(&ghost_replay, data, replay_size((Replay *)data));
    }
}
