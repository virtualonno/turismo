#include <sys/types.h>
#include <stdio.h>
#include <string.h>

#include "replay_file.h"

struct ReplayCard {
    ReplayDir dir;
    int edc;
    char tail_padding[0x1780 - 0x170c];
    char sectors[1024][REPLAY_SECTOR_SIZE];
};

struct ReplayArchive {
    char title_frames[512];
    struct ReplayCard card;
};

int mc_replay_get_block(char *buf, int entry_idx, int step);
unsigned int calc_edc(const unsigned char *buf, unsigned int len);
void load_as_replay(char *data, int unused_size);

int replay_archive_load_by_name(int replay, char *name, int output)
{
    struct ReplayCard *card;
    int found = 0;
    int count;
    int i, length;
    unsigned int edc;
    char *dest;

    card = &((struct ReplayArchive *)replay)->card;
    count = card->dir.count;
    for (i = 0; i < count; ++i) {
        if (strcmp(card->dir.entries[i].name, name) == 0) {
            found = 1;
            break;
        }
    }
    count = i;
    if (!found) {
        printf("file <%s> not found.\n", name);
        return 0;
    }
    printf("found %d:<%s>\n", count, name);
    i = 0;
    printf("sector : ");
    dest = (char *)output;
    for (;;) {
        int sector = mc_replay_get_block((char *)replay, count, i);
        printf("%d ", sector);
        if (sector < 0)
            break;
        memcpy(dest, card->sectors[sector], REPLAY_SECTOR_SIZE);
        dest += REPLAY_SECTOR_SIZE;
        ++i;
    }
    printf("\n");
    length = card->dir.entries[count].blocks * REPLAY_SECTOR_SIZE;
    edc = card->dir.entries[count].edc;
    if (edc != calc_edc((unsigned char *)output, length)) {
        printf("    edc error.\n");
        return 0;
    }
    printf("   edc <%d> ok.\n", edc);
    load_as_replay((char *)output, length);
    return 1;
}
