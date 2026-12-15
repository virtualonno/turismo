#include "gt_config.h"
#include <sys/types.h>
#include <libcd.h>
#include "gtmain_internal.h"

#if GT_LOCALE_WEST
extern int g_gtmain_xa_base_lba_us;
#endif
int cd_find_file(char *name, CdlFILE *file);

void xa_init_stream_sector(void)
{
    int cd_file[6];

    spu_set_cd_audio_enable(1);
    if (music_track_count() != 0) {
#if GT_LOCALE_WEST
        do {
        } while (cd_find_file(find_sky_or_music_file(), (CdlFILE *)cd_file) != 0);
        g_gtmain_xa_base_lba_us = CdPosToInt(cd_file);
#else
        if (cd_find_file((char *)music_archive_path(), (CdlFILE *)cd_file) == 0) {
            g_gtmain_xa_base_lba = CdPosToInt(cd_file);
        }
#endif
    }
}
