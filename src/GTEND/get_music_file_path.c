#include "gt_crt.h"
#include "gtend_internal.h"

int get_music_file_path_gtend(void)
{
    return crt_getenv("music.file");
}
