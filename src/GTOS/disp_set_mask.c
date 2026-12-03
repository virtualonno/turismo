#include "gtos_internal.h"

#include "common_disp_set_mask.inl"
#include "display.h"

void disp_set_mask(int on)
{
    common_disp_set_mask_body(&g_gtos_disp_state.disp_mask, on);
}
