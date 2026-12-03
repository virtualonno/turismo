#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "gtmain_internal.h"

extern int g_gtmain_disp_mask_state;

int video_set_disp_mask(int mask)
{
    g_gtmain_disp_mask_state = mask;
    SetDispMask((unsigned char)(mask != 0));
}
