/* Car database loading: read the file and point each of its tables at its strings. */
#include "carinf_db_def.h"

struct CarInfTable;
char *carinf_filename(void);
int carinf_size(void);
void *cd_load_file_retry(char *path, void *buf, unsigned int size, unsigned int out_len);
void carinf_relocate_table(CarinfTable *table);

CarinfDb *load_carinf_db(void *dest_buf)
{
    char *name = carinf_filename();
    int size = carinf_size();
    CarinfDb *p = (CarinfDb *)cd_load_file_retry(name, dest_buf, 0, size);

    if (p != 0) {
        int i;
        for (i = 0; i < CARINF_TABLE_COUNT; i++) {
            carinf_relocate_table((CarinfTable *)((char *)p + p->tables[i].offset));
        }
    }
    return p;
}
