/* Car database loading: read the file and point each of its tables at its strings. */
#include "car/carinf_db_def.h"
#include "cd/cd_decls.h"

struct CarInfTable;
char *carinf_filename(void);
int carinf_size(void);
void carinf_relocate_table(CarinfTable *table);

CarinfDb *load_carinf_db(unsigned char *dest_buf)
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
