#include "gtmain_internal.h"
#include "gt_render.h"

unsigned char *skip_packed_entries(unsigned char *p, int count)
{
    int i;

    p += 2;
    for (i = 0; i < count; i++) {
        p += p[0] + 2;
    }
    return p;
}

void index_packed_table(struct PackedPointerTable *tab)
{
    int count = tab->count;
    unsigned char *p = (unsigned char *)&tab->ptrs[count];
    int i;

    for (i = 0; i < count; i++) {
        tab->ptrs[i] = (unsigned short *)p;
        p = skip_packed_entries((unsigned short *)p, *(unsigned short *)p);
        if ((int)p & 1) {
            p++;
        }
    }
}
