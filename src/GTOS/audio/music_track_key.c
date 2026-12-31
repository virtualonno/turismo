#include "../system_dat.h"
#include "../gtos_internal.h"

int music_track_key(int track_idx)
{
    return pstr_skip(GTOS_SYSTEM_DAT->music_codes, track_idx) + 1;
}
