#include "gtmain_internal.h"

void ot_begin_frame(int buf_sel)
{
    clear_ots(buf_sel);
    prim_buf_select_video(buf_sel);
}
