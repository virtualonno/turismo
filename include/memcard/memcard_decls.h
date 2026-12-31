#ifndef GT_MEMCARD_DECLS_H
#define GT_MEMCARD_DECLS_H

#include "memcard/mc_dir_frame.h"
#include "replay/replay_file.h"

enum {
    MC_STATUS_BUSY = 0,
    MC_STATUS_OK = 1,
    MC_STATUS_ERROR = 2,
    MC_STATUS_NO_CARD = 3,
    MC_STATUS_NEW_CARD = 4,
    MC_STATUS_UNFORMATTED = 5
};

extern char mc_game_data_title[20];
extern char mc_setting_title[24];
extern char mc_replay_title[20];
extern int heap_largest_free(McDirFrame *dir, char *name);
extern int mc_decode_event_status(int ev_bits);
extern int mc_poll_state_gtmenu(void);
extern unsigned short g_gtmain_mc_last_status;
extern int mc_exit_delay_draw(void);
extern int mc_port_to_channel(int port);
extern void mc_replay_entry_delete(ReplayFileHeader *file, int slot);
/* Memory-card port probe status codes. */

#endif
