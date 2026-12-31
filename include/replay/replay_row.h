#ifndef REPLAY_ROW_H
#define REPLAY_ROW_H

/* Held two-button chord (in PadState.held, input[1]) that enables delete mode. */
#define REPLAY_DELETE_CHORD 0x0c00

/* Replay scroll-menu row kinds (ScrollMenuItem.param). */
enum {
    REPLAY_ROW_ENTRY_OK = 0,
    REPLAY_ROW_ENTRY_DISABLED = 1,
    REPLAY_ROW_NEW_FILE = 2,
    REPLAY_ROW_NEW_FILE_FULL = 3,
    REPLAY_ROW_EXIT = 4,
    REPLAY_ROW_OK = 5
};

#endif /* REPLAY_ROW_H */
