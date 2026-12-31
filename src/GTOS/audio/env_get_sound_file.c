#include "gt_crt.h"
#include "../gtos_internal.h"

int env_get_sound_file(void)
{
    return crt_getenv((int)"sound");
}
