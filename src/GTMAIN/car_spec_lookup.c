#include "gtmain_internal.h"
#include "gt_crt.h"

struct CarSpecSectionEntry {
    int f0, f4, f8;
};
struct CarDbDirectory {
    int pad[4];
    struct CarSpecSectionEntry ents[1];
};

char *find_car_spec_record(int car_idx, struct CarDbDirectory *db, int section)
{
    int idx = db_find_car_entry(car_code_by_index(car_idx), db, section);
    char *base;
    if (idx < 0) {
        idx = 0;
    }
    base = (char *)db + db->ents[section].f0 + 24;
    return base + idx * 108;
}

struct ArcadeCarSelectEntry {
    unsigned short id;
    unsigned char f2, f3, f4, f5;
};
struct ArcadeCarSpecRecord {
    unsigned short flags;
    char pad[90];
    unsigned char b92, b93, b94;
};
extern short g_gtmain_player_car_entry;
extern short g_gtmain_player_car_ids[];
extern char g_gtmain_player_car_records[];
struct CarDbDirectory;
void load_arcade_player_car_gtmain(int player_idx, char *buf)
{
    struct ArcadeCarSelectEntry *e = (struct ArcadeCarSelectEntry *)&g_gtmain_player_car_entry + player_idx;
    short id = e->id;
    struct ArcadeCarSpecRecord *rec;
    int t;
    int n;

    g_gtmain_player_car_ids[player_idx] = id;
    t = id;
    rec = (struct ArcadeCarSpecRecord *)g_gtmain_player_car_records + player_idx;
    n = 1;
    if (e->f5) {
        n = 2;
    }
    crt_memcpy(rec, find_car_spec_record(t, buf, n), 96);
    t = rec->flags;
    rec->flags = t | (e->f2 << 12);
    rec->b92 = e->f3;
    rec->b93 = e->f4;
    rec->b94 = e->f5;
}
