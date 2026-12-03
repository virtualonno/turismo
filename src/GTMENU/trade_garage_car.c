#include "gtmenu_internal.h"

char *trade_garage_get_car(int idx)
{
    int off = idx * 96 + 940;
    return off + g_gtmenu_trade_save_buf_ptr;
}
