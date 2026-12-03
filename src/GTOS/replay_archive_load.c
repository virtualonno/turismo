#include <sys/types.h>
#include <stdio.h>
#include <string.h>

struct ReplayEntry {
    char name[34];
    unsigned short blocks;
    char pad[12];
    unsigned int edc;
};

struct ReplayCard {
    unsigned char count;
    char pad[7];
    struct ReplayEntry entries[64];
    char reserved[2168];
    char sectors[1024][128];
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

    card = (struct ReplayCard *)(replay + 512);
    count = card->count;
    for (i = 0; i < count; ++i) {
        if (strcmp(card->entries[i].name, name) == 0) {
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
        memcpy(dest, card->sectors[sector], 128);
        dest += 128;
        ++i;
    }
    printf("\n");
    length = card->entries[count].blocks * 128;
    edc = card->entries[count].edc;
    if (edc != calc_edc((unsigned char *)output, length)) {
        printf("    edc error.\n");
        return 0;
    }
    printf("   edc <%d> ok.\n", edc);
    load_as_replay((char *)output, length);
    return 1;
}
