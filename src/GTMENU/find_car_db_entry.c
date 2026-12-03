#include "car_setup.h"
#include "gt_crt.h"
#include "gtmenu_internal.h"

int find_car_db_entry(const char *name, void *data, int group, int checkFlag)
{
    char *base = data;
    struct CarDbSectionEntry *groups = (struct CarDbSectionEntry *)(base + 16);
    struct EntryList *list;
    struct NameEntry *names;
    struct CarDbGroupEntry *entries;
    int count;
    int i = 0;

    list = (struct EntryList *)(base + groups[group].offset);
    base += groups[13].offset;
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
