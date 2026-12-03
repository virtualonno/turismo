#include "gtmain_internal.h"

int all_arcade_tracks_cleared_normal(void)
{
    int track;
    int v2;
    int v3;
    int v4;
    int v5;

    track = 0;
    v2 = (int)g_gtmain_arcade_progress_records;
    do {
        v3 = v2 + 0x8fc;
        v4 = v2 + 0x8ff;
        do {
            if ((unsigned char)((unsigned int)*(unsigned char *)v3 < 2) == 0) {
                ++v3;
            } else {
                v5 = 0;
                return v5;
            }
        } while ((unsigned char)(v3 < v4) != 0);
        ++track;
        v2 += 4;
    } while ((unsigned char)(track < 8) != 0);
    v5 = 1;
    return v5;
}

int all_arcade_tracks_cleared_hard(void)
{
    int track;
    int v2;
    int v3;
    int v4;
    int v5;

    track = 0;
    v2 = (int)g_gtmain_arcade_progress_records;
    do {
        v3 = v2 + 0x8fc;
        v4 = v2 + 0x8ff;
        do {
            if ((unsigned char)((unsigned int)*(unsigned char *)v3 < 4) == 0) {
                ++v3;
            } else {
                v5 = 0;
                return v5;
            }
        } while ((unsigned char)(v3 < v4) != 0);
        ++track;
        v2 += 4;
    } while ((unsigned char)(track < 8) != 0);
    v5 = 1;
    return v5;
}
