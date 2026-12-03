#include "boot_internal.h"

#include "common_disp_set_mask.inl"
extern int g_boot_disp_mask_state;

void disp_set_mask(int on)
{
    common_disp_set_mask_body(&g_boot_disp_mask_state, on);
}
