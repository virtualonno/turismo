#include "carinf_db_def.h"
#include "gt_crt.h"
#include "gtmain_internal.h"

extern char k_gtmain_carinf_filename[12];
extern char g_gtmain_carinf_filename_buf[];

char *carinf_filename(void)
{
    return (char *)crt_getenv_csv_field((int)k_gtmain_carinf_filename, 0, (int)g_gtmain_carinf_filename_buf);
}

int carinf_size(void)
{
    int field;
    int size_buf[4];

    field = crt_getenv_csv_field((int)k_gtmain_carinf_filename, 1, (int)&size_buf);
    return crt_atoi(field);
}

/* Relocates one car-info table: points it at the packed table after its fixed-size rows and
   indexes that table in place. */
void carinf_relocate_table(CarinfTable *data)
{
    char *rows = (char *)(data + 1);
    int size = data->count * data->entry_size;
    char *packed = rows + size;

    data->strings = (int *)packed;
    index_packed_table(packed);
}
