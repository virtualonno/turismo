#include "common_disp_set_mask.inl"
extern int g_gtend_disp_shown;

void disp_set_mask(int on)
{
    common_disp_set_mask_body(&g_gtend_disp_shown, on);
}
