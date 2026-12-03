#include <sys/types.h>
#include <libcd.h>
#include "gtmain_internal.h"

int cd_file_query_gtend(char *name, void *file);
void xa_init_stream_sector(void)
{
    int path;
    int cd_file[6];

    spu_set_cd_audio_enable(1);
    if (music_track_count() != 0) {
        path = music_archive_path();
        if (cd_file_query_gtend(path, (int)&cd_file) == 0) {
            g_gtmain_xa_base_lba = CdPosToInt((int)&cd_file);
        }
    }
}
