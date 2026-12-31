#include "../gtos_internal.h"

static void tune_all_refresh_labels(void)
{
    int group_idx;

    group_idx = 0;
    do {
        tune_group_refresh_labels(group_idx);
        ++group_idx;
    } while ((unsigned char)(group_idx < 4) != 0);
}
