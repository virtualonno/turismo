#include "car/car_decls.h"
#include "../carinf_db.h"
#include "graphics/gt_render.h"
#include "../system_dat.h"
#include "../gtmenu_internal.h"
#include "../gtmenu_domain_decls.h"

unsigned char *string_table_nth(unsigned char *p, int count)
{
    int i;

    p += 2;
    for (i = 0; i < count; i++) {
        p += p[0] + 2;
    }
    return p;
}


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

int get_car_color_count_gtmenu(int car_index)
{
    return *(unsigned char *)packed_u16_list_at(((SystemDat *)g_system_dat_buf)->car_colors, car_index);
}

int get_car_color_table(int car_idx)
{
    return (int)packed_u16_list_at(((SystemDat *)g_system_dat_buf)->car_colors, car_idx);
}

struct CarColorKeyEntry {
    unsigned char val;
    signed char key;
};
struct CarColorKeyTable {
    unsigned char count;
    struct CarColorKeyEntry entries[1];
};

int find_car_color_by_key(int key, struct CarColorKeyTable *tab)
{
    int i;

    key |= 0x20;
    for (i = 0; i < tab->count; i++) {
        if (key == tab->entries[i].key) {
            return tab->entries[i].val;
        }
    }
    return -1;
}

int find_car_color_code(int color, struct CarColorTable *tab)
{
    int i;

    for (i = 0; i < tab->count; i++) {
        if (color == tab->entries[i].color) {
            return tab->entries[i].code;
        }
    }
    return 0;
}

/* Car database: a car's colour name, looked up in the colour table by the colour's code letter. */

typedef struct CarColorEntry {
    unsigned short car;     /* car index + 1 */
    char codes[16];         /* colour code letters */
    int names[16];          /* string keys: group << 16 | string */
} CarColorEntry;


int get_car_color_name(int car, int code, CarinfDb *db)
{
    CarinfTable *table;
    CarColorEntry *entry;
    int i;
    char key;

    key = code | 0x20;
    table = (CarinfTable *)((char *)db + db->tables[CARINF_COLOR_TABLE].offset);
    entry = (CarColorEntry *)(table + 1);
    for (i = 0; i < (int)table->count; i++, entry++) {
        if (car == entry->car) {
            break;
        }
    }
    if (i != table->count) {
        char *codes = entry->codes;
        int *names = entry->names;
        for (i = 0; i < 16; i++, names++) {
            if (*codes++ == key) {
                int name = *names;
                return string_table_nth(table->strings[(name >> 16) + 1], name & 0xffff) + 1;
            }
        }
    }
    return 0;
}
