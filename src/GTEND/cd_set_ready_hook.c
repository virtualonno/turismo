#include "gtend_internal.h"

int cd_set_ready_hook(int hook)
{
    int prev_hook;

    prev_hook = cd_ready_hook;
    cd_ready_hook = hook;
    return prev_hook;
}
