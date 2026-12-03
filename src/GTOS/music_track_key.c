#include "gtos_internal.h"

extern int g_gtos_sysdat_bgm_codes;

int music_track_key(int track_idx)
{
    return pstr_skip(g_gtos_sysdat_bgm_codes, track_idx) + 1;
}
