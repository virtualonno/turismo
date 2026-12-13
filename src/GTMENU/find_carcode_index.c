#include "part_table.h"
#include "gt_crt.h"
#include "gtmenu_internal.h"
#include "car_setup.h"

/* The index of the car code equal to code in the car-code list, or -1 when none is. */

int find_carcode_index(int code)
{
    int count;
    int index;

    count = get_carcode_count();
    for (index = 0; index < count; index++) {
        if (strcmp(code, get_carcode_entry(index)) == 0) {
            return index;
        }
    }
    return -1;
}

int find_car_db_entry(const char *name, void *data, int group, int checkFlag)
{
    char *base = data;
    struct DbEnt *groups = ((struct DbHdr *)data)->ents;
    struct EntryList *list;
    struct NameEntry *names;
    struct CarDbGroupEntry *entries;
    int count;
    int i = 0;

    list = (struct EntryList *)(base + groups[group].off);
    base += groups[PART_TABLE_CAR].off;
    names = ((struct NameList *)base)->entries;
    count = list->count;
    entries = list->entries;
    for (; i < count; i++) {
        struct CarDbGroupEntry *entry = (struct CarDbGroupEntry *)(i * sizeof(*entries) + (unsigned long)entries);
        int index = entry->nameIndex;

        if (index != 0 && strcmp(names[index - 1].name, name) == 0) {
            if (!checkFlag)
                return i;
            if (entry->flag != 0)
                return i;
        }
    }
    return -1;
}
