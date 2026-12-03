#include <stdio.h>
#include "gt_crt.h"
#include "part_table.h"
#include "region.h"
#include "gtmain_internal.h"

struct Garage {
    char before_count_padding[14];
    short count;
    int ids[100];
    struct { unsigned short flags; char d[94]; } records[100];
};

extern struct Garage g_gtmain_garage_header;
extern char g_gtmain_car_param_db_buf[];

typedef struct {
    unsigned short code;
    char rest[106];
} CarTemplateRow;
typedef struct {
    char before_id[412];
    int id;
    char tail[CAR_RECORD_SIZE - 416];
} CarSpecIdRow;
#ifdef VERSION_WEST
unsigned int timer_seed_west(void);
#endif

int garage_add_car(char *name)
{
    struct Garage *g;
    char *tbl;
    int seed;
    int n;
    int count;
    int idx;
    CarTemplateRow *template_row;
    CarTemplateRow *templates;
    CarSpecIdRow *cars;

#ifdef VERSION_WEST
    seed = timer_seed_west();
#else
    seed = *(volatile unsigned short *)0x1f801120;
#endif
    n = car_paint_count(find_car_index_by_code((int)name));
    n = (unsigned int)lcg_next(&seed) % n;
    g = &g_gtmain_garage_header;
    count = g->count;
    if (count >= 100) {
        return 0;
    }
    tbl = g_gtmain_car_param_db_buf;
    load_carinf_db((int)tbl);
    reset_loaded_course();
    idx = db_find_car_entry((int)name, (int)tbl, 0);
    if (idx < 0) {
        printf("Garage add: %s not found\n", name);
        idx = 0;
    }
    templates = (CarTemplateRow *)(tbl + ((struct DbHdr *)tbl)->ents[0].off + 24);
    template_row = &templates[idx];
    crt_memcpy(&g->records[count], template_row, 96);
    g->records[count].flags |= n << 12;
    cars = (CarSpecIdRow *)(tbl + ((struct DbHdr *)tbl)->ents[13].off) - 1;
    g->ids[count] = cars[template_row->code & 0xfff].id;
    g->count++;
    return 1;
}

void clear_opponent_lineup(void)
{
    crt_memset((int)g_gtmain_ai_car_packed_ids, 0, 0xc);
}

int find_car_group_index(char ***tab, char *name)
{
    int i;
    char **list;
    char **p;

    for (i = 0; (list = tab[i]) != 0; i++) {
        p = list;
        while (*p != 0) {
            if (strcmp(name, *p) == 0)
                return i;
            p++;
        }
    }
    return -1;
}

int ptr_list_length(int *list)
{
    int i = 0;
    while (list[i] != 0) {
        i++;
    }
    return i;
}
