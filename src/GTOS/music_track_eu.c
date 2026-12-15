#include "gt_config.h"
#include "system_dat.h"
#if GT_LOCALE_EU
char *pstr_skip(char *p, int count);

int music_track_count(void)
{
    int count;

    count = GTOS_SYSTEM_DAT->music_count;
    return count;
}

int music_track_title_eu(int track_index)
{
    return (int)(pstr_skip(GTOS_SYSTEM_DAT->music_titles, track_index) + 1);
}
#endif
