#include "gtmenu_internal.h"
#include "gt_crt.h"

extern char g_gtmenu_carinf_file_path_buf[];
char *crt_getenv_csv_field(const char *name, int idx, char *out);

int get_carinf_filename(void)
{
    return crt_getenv_csv_field((int)k_gtmenu_carinf_filename, 0, (int)g_gtmenu_carinf_file_path_buf);
}


int get_carinf_load_size(void)
{
    int field_str;
    int field_buf[4];

    field_str = crt_getenv_csv_field((int)k_gtmenu_carinf_filename, 1, (int)&field_buf);
    return crt_atoi(field_str);
}
