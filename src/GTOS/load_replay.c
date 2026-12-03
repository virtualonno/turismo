#include "replay_file.h"
#include "gtos_internal.h"

unsigned int calc_edc(const unsigned char *buf, unsigned int len);
#ifndef GTOS_REPLAY_JOINED
int printf();
#endif
void load_as_ghost(char *data, int unused_size);
void load_as_replay(char *data, int unused_size);

int load_replay(int file, int index, int as_ghost)
{
    ReplayDir *dir = (ReplayDir *)g_gtos_replay_header_ptr;
    int size = dir->entries[index].blocks * REPLAY_SECTOR_SIZE;
    int edc = dir->entries[index].edc;
    char *data = g_gtos_replay_card_buf_ptr + sizeof(ReplayFileHeader);

    if (edc != calc_edc(data, size)) {
        printf("    edc error.\n");
        return -1;
    }
    printf("    edc <%d>\n", edc);
    if (as_ghost != 0) {
        printf("load replay as ------------- Ghost\n");
        load_as_ghost(data, size);
    } else {
        printf("load replay as ------------- Replay\n");
        load_as_replay(data, size);
    }
    return 0;
}
