#include "gt_crt.h"
#include "gtmain_internal.h"

static int arcade_car_count(void)
{
    int env_val;

    env_val = crt_getenv((int)"arcade.car");
    return crt_atoi(env_val);
}

extern char g_gtmain_carinf_lookup_buf[];

asm("\t.extern\tg_gtmain_carinf_lookup_buf, 8\n");

static char *arcade_car_list_entry(int idx)
{
    return crt_getenv_csv_field("arcade.car.list", idx, g_gtmain_carinf_lookup_buf);
}
