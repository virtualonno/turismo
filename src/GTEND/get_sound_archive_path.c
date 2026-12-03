#include "gt_crt.h"
#include "gtend_internal.h"

int get_sound_archive_path(void)
{
    return crt_getenv("sound");
}
