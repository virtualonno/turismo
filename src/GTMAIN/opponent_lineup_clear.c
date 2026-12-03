#include "gt_crt.h"
#include "gtmain_internal.h"


void clear_opponent_lineup(void)
{
    crt_memset((int)g_gtmain_ai_car_packed_ids, 0, 0xc);
}
