#include <sys/types.h>
#include <libcd.h>
#include "system_dat_def.h"
#include "gtend_internal.h"

int cd_file_query_gtend();

void stream_dat_locate(void)
{
    int cd_file[6];

    do {
    } while (cd_file_query_gtend((int)"stream.dat", (int)&cd_file) != 0);
    g_gtend_stream_dat_lba = CdPosToInt((int)&cd_file);
}

/* Point the movie stream at clip `movie` of STREAM.DAT, using system.dat's table
   of (sector_offset, sector_count) pairs. */

void stream_dat_select_movie(int movie)
{
    MovieClip *clip;

    /* kept: offset + base integer add keeps clip in $a0 */
    clip = (MovieClip *)(movie * (int)sizeof(MovieClip) + (int)((SystemDat *)g_system_dat_buf)->movie_clips);
    movie_set_sectors(clip->sector_offset + g_gtend_stream_dat_lba, clip->sector_count);
}

extern int g_gtend_music_file_lba;

void music_file_locate(void)
{
    int cd_file[6];

    spu_set_cd_enable(1);
    if (system_dat_music_count_gtend() != 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
        do {
        } while (cd_file_query_gtend(get_music_file_path_gtend(), (int)&cd_file) != 0);
        g_gtend_music_file_lba = CdPosToInt((int)&cd_file);
#else
        int music_path = get_music_file_path_gtend();
        if (cd_file_query_gtend(music_path, (int)&cd_file) == 0) {
            g_gtend_music_file_lba = CdPosToInt((int)&cd_file);
        }
#endif
    }
}
