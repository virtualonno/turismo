#ifndef REPLAY_H
#define REPLAY_H

#include "replay/replay_decls.h"

extern Replay replays[2];
extern Replay ghost_replay;     /* replays[1] under its own symbol: a loaded ghost, or player 2's replay */

int replay_size(Replay *replay);
void replay_copy_in(Replay *replay, char *src, int size);

#endif
