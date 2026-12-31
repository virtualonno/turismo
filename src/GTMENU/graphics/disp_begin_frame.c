#include "../gtmenu_internal.h"

void disp_begin_frame(int buffer_select)
{
    disp_reset_ot(buffer_select);
    prim_buf_select_disp(buffer_select);
}
