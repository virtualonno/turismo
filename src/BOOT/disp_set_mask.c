/* Display: shows or masks the display and records the requested state. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "disp_state.h"
#include "boot_internal.h"

extern DispState g_boot_disp;

void disp_set_mask(int on)
{
    g_boot_disp.disp_mask = on;
    SetDispMask(on != 0);
}
