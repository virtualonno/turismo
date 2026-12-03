#include "gtmenu_internal.h"

int trade_garage_get_price(int idx)
{
    return ((int *)(g_gtmenu_trade_save_buf_ptr + 0x21c))[idx];
}
