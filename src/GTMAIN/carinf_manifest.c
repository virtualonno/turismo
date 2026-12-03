#include "gt_crt.h"
#include "gtmain_internal.h"

extern char k_gtmain_carinf_filename[];
extern char g_gtmain_carinf_filename_buf[];

int carinf_filename(void)
{
    return crt_getenv_csv_field((int)k_gtmain_carinf_filename, 0, (int)g_gtmain_carinf_filename_buf);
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
struct CarInfTable {
    char before_row_count_padding[14];
    unsigned short row_count;
    char *packed;
    int row_size;
    char rows[1];
};


void carinf_relocate_table(struct CarInfTable *data)
{
    char *rows = data->rows;
    int size = data->row_count * data->row_size;
    char *packed = rows + size;

    data->packed = packed;
    index_packed_table(packed);
}
