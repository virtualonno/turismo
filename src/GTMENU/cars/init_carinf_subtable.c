/* Car database loading: point a table at the string table that follows its entries. */
#include "../carinf_db.h"
#include "../gtmenu_internal.h"

void carinf_relocate_table(CarinfTable *table)
{
    char *entries = (char *)(table + 1);
    int size = table->count * table->entry_size;
    int *strings = (int *)(entries + size);

    table->strings = strings;
    init_string_table_ptrs(strings);
}
