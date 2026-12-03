#include "arcade_unlock.h"

static int count_unlocked_bonus_tracks(void)
{
    int count;
    int v2;

    count = 0;
    v2 = 0;
    do {
        count = count + arcade_entry_unlocked(v2 + 8);
        ++v2;
    } while ((unsigned char)(v2 < 4) != 0);
    return count;
}
