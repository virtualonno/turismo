static __inline__ struct CarDbGroupEntry *car_db_group_entry_ptr(struct CarDbGroupEntry *e)
{
    return e;
}

int CAR_DB_FIND_ENTRY_FN(const char *name, void *data, int group, int checkFlag)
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
        struct CarDbGroupEntry *entry = car_db_group_entry_ptr(&entries[i]);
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
