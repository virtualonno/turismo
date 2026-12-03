#include <sys/types.h>
#include <libcd.h>
#include "system_dat_def.h"
#include "gtos_internal.h"

int cd_find_file(const char *name, CdlFILE *file);

void stream_file_locate(void)
{
    int cd_file[6];

    do {
    } while (cd_find_file("stream.dat", (CdlFILE *)&cd_file) != 0);
    g_gtos_stream_dat_base_lba = CdPosToInt((CdlLOC *)&cd_file);
}

/* Movie: streams one clip of STREAM.DAT, its sectors taken from SYSTEM.DAT's clip table. */

extern int g_gtos_sysdat_stream_movies;   /* MovieClip * */

void movie_select_clip(int clip)
{
    MovieClip *entry;

    /* explicit shift-add preserves exact entry pointer computation */
    entry = (MovieClip *)((clip << 3) + g_gtos_sysdat_stream_movies);
    movie_set_sectors(entry->sector_offset + g_gtos_stream_dat_base_lba, entry->sector_count);
}

int music_file_pos = 0;
int xa_track_start = 0;
int xa_track_size = 0;

void music_file_init(void)
{
    int file[6];

    spu_set_cd_enable(1);
    if (music_track_count() != 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
        do {
        } while (cd_find_file((const char *)env_get_music_file(), (CdlFILE *)file) != 0);
        music_file_pos = CdPosToInt((CdlLOC *)file);
#else
        if (cd_find_file((const char *)env_get_music_file(), (CdlFILE *)file) == 0) {
            music_file_pos = CdPosToInt(file);
        }
#endif
    }
}
