#include "gt_crt.h"
#include "../gtmain_internal.h"

int music_archive_path(void)
{
    return crt_getenv((int)"music.file");
}
