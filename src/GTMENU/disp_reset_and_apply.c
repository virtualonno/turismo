#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "gtmenu_internal.h"

void disp_reset_and_apply(void)
{
    ResetGraph(1);
    disp_apply_envs();
}
