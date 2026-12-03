#include "car_setup.h"
#include "engine_curve.h"
#include "game_mode.h"
#include "gt_crt.h"
#include "part_table.h"
#include "record_store.h"
#include "start_kind.h"
#include "gtmain_internal.h"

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

/* Resolves a player's car to its index in the car list from the car's code
   in the car database; with the record's halfword at 34 set, the code's
   variant with 'r' fifth. */

int find_car_index_by_code(int code);

void resolve_car_model_id(int player, int car_db)
{
    char code[32];
    int id;
    int variant;
    int n;
    int off = player * 96;

    /* each player's car record is 96 bytes; its first halfword's low 12 bits number the car */
    id = *(unsigned short *)(g_gtmain_player_car_records + off);
    id &= 0xfff;
#if defined(VERSION_US) || defined(VERSION_EU)
    n = id * 53;
    id = find_car_index_by_code((int)crt_strcpy(code, (char *)(car_db + ((struct DbHdr *)car_db)->ents[13].off + n * 8 - 400)));
#else
    n = id * 7;
    id = find_car_index_by_code((int)crt_strcpy(code, (char *)(car_db + ((struct DbHdr *)car_db)->ents[13].off + n * 64 - 424)));
#endif
    if (*(unsigned short *)((g_gtmain_player_car_records + 34) + off) != 0) {
        code[4] = 'r';
        variant = find_car_index_by_code((int)code);
        if (variant >= 0) {
            id = variant;
        }
    }
    g_gtmain_player_car_ids[player] = id;
}

void load_garage_player_car(int player_slot, int garage_idx, int param)
{
    crt_memcpy(g_gtmain_player_car_records + player_slot * 96, g_gtmain_garage_record_store.records + garage_idx * 96, 96);
    resolve_car_model_id(player_slot, param);
}

/* Player car: copies a 96-byte car record into a player's slot and resolves its car. */

void load_player_car_record(int player, int record, int car_db)
{
    crt_memcpy(g_gtmain_player_car_records + player * 96, record, 96);
    resolve_car_model_id(player, car_db);
}

extern char g_gtmain_session_settings[];

void save_player_car_record(void)
{
    unsigned char mode = g_gtmain_garage_record_store.mode;
    if (mode == 2) {
        unsigned char other = g_gtmain_session_settings[1];
        if (other != mode && other != 4) {
            crt_memcpy(g_gtmain_garage_record_store.records + g_gtmain_garage_record_store.current * 96, g_gtmain_player_car_records, 96);
        }
    }
}

void build_car_spec_from_parts(CarSpec *dst, TuneCar *settings, struct DbHdr *db);

void build_opponent_car_specs(char *db, int section)
{
    int i;
    for (i = 1; i < 6; i++) {
        void *p = find_car_spec_record(g_gtmain_ai_car_packed_base[i] & 0x1ff, db, section);
        build_car_spec_from_parts((CarSpec *)(g_gtmain_car_specs + i * 386), (TuneCar *)p, (struct DbHdr *)db);
    }
}

/* Race car specs: builds each car's runtime spec from the car and part database, and reads
   that database's tables and part names. */

asm("\t.extern\tg_gtmain_car_param_db_buf, 0x1060\n");
extern char g_gtmain_car_param_db_buf[0x1060];

extern char g_gtmain_replay_primary_spec_param;
extern char g_gtmain_p2_car_entry[];

void init_race_car_specs(char *buf, int start_kind, int game_mode, int opponent_table)
{
    int n;
    int i;

    g_gtmain_replay_primary_spec_param = opponent_table;
    load_carinf_db((int)buf);
    build_opponent_car_specs(buf, opponent_table);
    n = 1;
    switch (game_mode) {
    case GAME_MODE_2P_BATTLE:
        switch (start_kind) {
        case START_GTOS:
            load_arcade_player_car_gtmain(0, buf);
            load_arcade_player_car_gtmain(1, buf);
            break;
        case START_GTMENU:
            load_player_car_record(0, (int)&g_gtmain_player_car_entry, (int)buf);
            load_player_car_record(1, (int)g_gtmain_p2_car_entry, (int)buf);
            break;
        }
        n = 2;
        break;
    case GAME_MODE_TIME_TRIAL:
        load_player_car_record(1, (int)g_gtmain_replay_ghost_car_spec, (int)buf);
        n = 2;
    default:
        switch (start_kind) {
        case START_GTOS:
            load_arcade_player_car_gtmain(0, buf);
            break;
        case START_GTMENU:
            load_garage_player_car(0, g_gtmain_garage_record_store.current, (int)buf);
            break;
        }
        break;
    }
    for (i = 0; i < n; i++) {
        build_car_spec_from_parts((CarSpec *)(g_gtmain_car_specs + i * 386), (TuneCar *)(g_gtmain_player_car_records + i * 96), (struct DbHdr *)buf);
    }
}

void rebuild_player_car_spec(void)
{
    build_car_spec_from_parts((CarSpec *)g_gtmain_car_specs, (TuneCar *)g_gtmain_player_car_records, (struct DbHdr *)g_gtmain_car_param_db_buf);
}

int get_car_name_stub(int id)
{
    char *rows = (char *)car_db_section_ptr(13);
#if defined(VERSION_US) || defined(VERSION_EU)
    return car_name_by_index(find_car_index_by_code((int)(rows + (id * 424 - 424))));
#else
    return car_name_by_index(find_car_index_by_code((int)(rows + (id * 448 - 448))));
#endif
}

int car_db_section_ptr(int table)
{
    struct DbHdr *db = (struct DbHdr *)g_gtmain_car_param_db_buf;

    return (int)((struct Tab *)((char *)db + db->ents[table].off))->data;
}

int car_db_section_count(int table)
{
    struct DbHdr *db = (struct DbHdr *)g_gtmain_car_param_db_buf;

    return ((struct Tab *)((char *)db + db->ents[table].off))->count;
}

/* Copies a part's name into name: the texts its row refers to, each reference a group in
   the high half and an entry in the low half. */
void get_part_name(int table, int id, char *name)
{
    struct DbHdr *db = (struct DbHdr *)g_gtmain_car_param_db_buf;
    struct Tab *tab;
    unsigned int *refs;
    unsigned int ref;

    tab = (struct Tab *)((char *)db + db->ents[table].off);
    refs = (unsigned int *)part_info_ptr(table, id, (int)db);
    ref = refs[0];
    crt_strcpy(name, skip_packed_entries(tab->text->groups[ref >> 16], ref & 0xffff) + 1);
    ref = refs[1];
    crt_strcat(name, skip_packed_entries(tab->text->groups[ref >> 16], ref & 0xffff) + 1);
#if !defined(VERSION_US) && !defined(VERSION_EU)
    switch (table) {
    case 15:
    case 17:
    case 21:
    case 28:
        return;
    }
    ref = refs[2];
    crt_strcat(name, skip_packed_entries(tab->text->groups[ref >> 16], ref & 0xffff) + 1);
#endif
}

void refresh_player_car_spec(void)
{
    build_car_spec_from_parts((CarSpec *)g_gtmain_car_specs, (TuneCar *)g_gtmain_player_car_records, (struct DbHdr *)g_gtmain_car_param_db_buf);
}
#if !defined(VERSION_US) && !defined(VERSION_EU)
asm("\t.globl\tget_part_count\nget_part_count = car_db_section_count\n");
#endif
