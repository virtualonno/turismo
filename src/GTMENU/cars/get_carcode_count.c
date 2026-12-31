#include "../system_dat.h"
#include "../gtmenu_internal.h"
#include "gt_crt.h"

int get_carcode_count(void)
{
    int count;

    count = ((SystemDat *)g_system_dat_buf)->car_count;
    return count;
}

unsigned char *get_carcode_entry(int index)
{
    int off = index * 6 + 32;
    return ((SystemDat *)g_system_dat_buf)->car_codes + off;
}

static char g_gtmenu_carinf_file_path_buf[16];
char *crt_getenv_csv_field(const char *name, int idx, char *out);

char *carinf_filename(void)
{
    return crt_getenv_csv_field(k_gtmenu_carinf_filename, 0, g_gtmenu_carinf_file_path_buf);
}

int carinf_size(void)
{
    int field_str;
    int field_buf[4];

    field_str = crt_getenv_csv_field((int)k_gtmenu_carinf_filename, 1, (int)&field_buf);
    return crt_atoi(field_str);
}
