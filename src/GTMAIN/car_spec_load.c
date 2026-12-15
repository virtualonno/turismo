#include "gt_config.h"
#include "gt_race_manifests.h"
#include "region.h"
#include "car_record.h"
#include "car_setup.h"
#include "engine_curve.h"
#include "game_mode.h"
#include "gt_crt.h"
#include "part_table.h"
#include "record_store.h"
#include "start_kind.h"
#include "gtmain_internal.h"
#include "gtmain_player_car_records.h"

struct CarSpecSectionEntry {
    int offset, size, count;
};
struct CarDbDirectory {
    unsigned char pad_00[16];
    struct CarSpecSectionEntry ents[1];
};

char *find_car_spec_record(int car_idx, struct CarDbDirectory *db, int section)
{
    int idx = db_find_car_entry((int)car_code_by_index(car_idx), (int)db, section);
    char *base;
    if (idx < 0) {
        idx = 0;
    }
    base = (char *)db + db->ents[section].offset + 24;
    return base + idx * 108;
}

struct ArcadeCarSelectEntry {
    unsigned short id;
    unsigned char color, control_mode, transmission_mode, physics_mode;
};
struct CarDbDirectory;
void load_arcade_player_car_gtmain(int player_idx, char *buf)
{
    struct ArcadeCarSelectEntry *e = (struct ArcadeCarSelectEntry *)&g_gtmain_player_car_entry + player_idx;
    short id = e->id;
    struct GtmainPlayerCarRecords *rec;
    int t;
    int n;

    g_gtmain_player_car_ids[player_idx] = id;
    t = id;
    rec = (struct GtmainPlayerCarRecords *)g_gtmain_player_car_records + player_idx;
    n = 1;
    if (e->physics_mode) {
        n = 2;
    }
    crt_memcpy(rec, find_car_spec_record(t, (struct CarDbDirectory *)(void *)buf, n), 96);
    t = rec->car_id;
    rec->car_id = t | (e->color << 12);
    rec->b92 = e->control_mode;
    rec->b93 = e->transmission_mode;
    rec->b94 = e->physics_mode;
}

/* Resolves a player's car to its index in the car list from the car's code
   in the car database; with the record's halfword at 34 set, the code's
   variant with 'r' fifth. */


void resolve_car_model_id(int player, int car_db)
{
    char code[32];
    int id;
    int variant;
    int n;
    int off = player * sizeof(struct CarParts);
    struct CarParts *first = (struct CarParts *)(void *)g_gtmain_player_car_records;

    /* each player's car record is 96 bytes; its first halfword's low 12 bits number the car */
    id = ((struct CarParts *)(void *)(g_gtmain_player_car_records + off))->setup.car_id;
    id &= 0xfff;
    n = id * CAR_SPEC_DB_ID_MUL;
    id = find_car_index_by_code((int)crt_strcpy(code, (char *)((char *)car_db + ((struct DbHdr *)car_db)->ents[13].off + n * CAR_SPEC_DB_ID_SCALE - (CAR_RECORD_SIZE - 24))));
    if (((struct CarParts *)(void *)((char *)first + off))->setup.parts[PART_TABLE_RACING_MOD - PART_TABLE_ENGINE_BALANCE] != 0) {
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
    crt_memcpy(g_gtmain_player_car_records + player * 96, (const void *)record, 96);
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

static void build_opponent_car_specs(char *db, int section)
{
    int i;
    for (i = 1; i < 6; i++) {
        void *p = find_car_spec_record(g_gtmain_ai_car_packed_base[i] & 0x1ff, (struct CarDbDirectory *)(void *)db, section);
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
    load_carinf_db(buf);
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
        /* fallthrough */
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

int get_car_name_by_code(int id)
{
    struct NameEntry *rows = (struct NameEntry *)car_db_section_ptr(PART_TABLE_CAR);
    return car_name_by_index(find_car_index_by_code((int)rows[id - 1].name));
}

int car_db_section_ptr(int table)
{
    struct DbHdr *db = (struct DbHdr *)g_gtmain_car_param_db_buf;

    return (int)((struct Tab *)(void *)((char *)db + db->ents[table].off))->data;
}

int car_db_section_count(int table)
{
    struct DbHdr *db = (struct DbHdr *)g_gtmain_car_param_db_buf;

    return ((struct Tab *)(void *)((char *)db + db->ents[table].off))->count;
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
    crt_strcpy(name, (const char *)skip_packed_entries(tab->text->groups[ref >> 16], ref & 0xffff) + 1);
    ref = refs[1];
    crt_strcat(name, (const char *)skip_packed_entries(tab->text->groups[ref >> 16], ref & 0xffff) + 1);
#if GT_LOCALE_JP
    switch (table) {
    case 15:
    case 17:
    case 21:
    case 28:
        return;
    }
    ref = refs[2];
    crt_strcat(name, (const char *)skip_packed_entries(tab->text->groups[ref >> 16], ref & 0xffff) + 1);
#endif
}

void refresh_player_car_spec(void)
{
    build_car_spec_from_parts((CarSpec *)g_gtmain_car_specs, (TuneCar *)g_gtmain_player_car_records, (struct DbHdr *)g_gtmain_car_param_db_buf);
}
