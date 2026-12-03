#include "gt_render.h"
#include "gtmenu_internal.h"

unsigned char *string_table_nth(unsigned char *p, int count);

void init_string_table_ptrs(struct PackedPointerTable *tab)
{
    int count = tab->count;
    unsigned char *p = (unsigned char *)&tab->ptrs[count];
    int i;

    for (i = 0; i < count; i++) {
        tab->ptrs[i] = (unsigned short *)p;
        p = string_table_nth((unsigned short *)p, *(unsigned short *)p);
        if ((int)p & 1) {
            p++;
        }
    }
}
