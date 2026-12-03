/* Display: shows or masks the display and records the requested state. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

static __inline__ void common_disp_set_mask_body(int *mask_state, int on)
{
    *mask_state = on;
    SetDispMask(on != 0);
}
