#include "input/pad_mgr.h"
#include "../gtmain_internal.h"
#include "input/input_decls.h"

void pad_set_actuator(int port, int small_motor, int large_motor)
{
    PadMgr *mgr = (PadMgr *)g_gtmain_pad_driver_state;
    mgr->slots[port].v0 = small_motor;
    mgr->slots[port].v1 = large_motor;
    mgr->slots[port].dirty = 1;
}
