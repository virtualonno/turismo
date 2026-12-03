/* Formats a tuning part's display name, optionally prefixed with the current car's name. */
#include "car_db.h"
#include "car_list.h"
#include "carinf_db.h"
#include "garage_car.h"
#include "part_type.h"
#include "gt_crt.h"

#define CARINF_CAR_TABLE 0x0d


#if defined(VERSION_US) || defined(VERSION_EU)
static const char s_part_name_fallback[8] = "????";
extern char *k_gtmenu_part_clutch_names[];
extern char *k_gtmenu_part_flywheel_names[];
extern char *k_gtmenu_part_gearkit_names[];
extern char *k_gtmenu_part_intercooler_names[];
extern char *k_gtmenu_part_weight_red_names[];
extern char *k_gtmenu_part_muffler_names[];
extern char *k_gtmenu_part_na_tune_names[];
extern char *k_gtmenu_part_propshaft_names[];
extern char *k_gtmenu_part_racemod_names[];
extern char *k_gtmenu_part_stabilizer_names[];
extern char *k_gtmenu_part_suspension_names[];
extern char *k_gtmenu_part_turbine_names[];
extern char *k_gtmenu_part_tire_names[];
extern char g_gtmenu_west_part_full_buf[];
static char g_gtmenu_west_part_short_buf[128];
asm("\t.extern\tg_gtmenu_west_part_short_buf, 128\n");
extern char g_gtmenu_us_loc_str_buf[];
extern char g_gtmenu_loc_part_brake_ctrl[];
extern char g_gtmenu_loc_part_displacement_up[];
extern char g_gtmenu_loc_part_port_polish[];
extern char g_gtmenu_loc_part_brakes[];
extern char g_gtmenu_loc_part_na_tune[];
extern char g_gtmenu_loc_part_clutch[];
extern char g_gtmenu_loc_part_turbo[];
extern char g_gtmenu_loc_part_suspension[];
extern char g_gtmenu_loc_part_tires[];
extern char g_gtmenu_loc_part_driveshaft[];
extern char g_gtmenu_loc_part_muffler[];
extern char g_gtmenu_loc_part_intercooler[];
extern char g_gtmenu_loc_part_computer[];
extern char g_gtmenu_loc_part_front_stab[];
extern char g_gtmenu_loc_part_rear_stab[];
extern char g_gtmenu_loc_part_transmission[];
GarageCar *garage_get_car(int);
int garage_get_current_car(void);
char *crt_strcpy(char *, const char *);

typedef struct {
    unsigned char before_name[0x1c];
    unsigned char name_idx;
    unsigned char tail[3];
} PartNameRowRacingMod;

typedef struct {
    unsigned char before_name[0x39];
    unsigned char name_idx;
    unsigned char tail[14];
} PartNameRowSuspension;

typedef struct {
    unsigned char before_name[0x07];
    unsigned char name_idx;
    unsigned char tail[12];
} PartNameRowCompact;

typedef struct {
    unsigned char before_name[0x34];
    unsigned short name_idx;
    unsigned char tail[14];
} PartNameRowTransmission;

typedef struct {
    unsigned char before_name[0x09];
    unsigned char name_idx;
    unsigned char tail[14];
} PartNameRowClutch;

typedef struct {
    unsigned char before_name[0x16];
    unsigned char name_idx;
    unsigned char tail[13];
} PartNameRowMuffler;

typedef struct {
    unsigned char before_name[0x13];
    unsigned char name_idx;
    unsigned char tail[12];
} PartNameRowIntercooler;

typedef struct {
    unsigned char before_name[0x20];
    unsigned char name_idx;
    unsigned char tail[3];
} PartNameRowNaTuning;

typedef struct {
    unsigned char before_name[0x1e];
    unsigned char name_idx;
    unsigned char tail[25];
} PartNameRowTurbine;

typedef struct {
    unsigned char before_name[0x10];
    unsigned char name_idx;
    unsigned char tail[3];
} PartNameRowWeightRed;

typedef union {
    CarinfTable header;
    struct { CarinfTable hdr; PartNameRowRacingMod rows[1]; } racing_mod;
    struct { CarinfTable hdr; PartNameRowSuspension rows[1]; } suspension;
    struct { CarinfTable hdr; PartNameRowCompact rows[1]; } compact;
    struct { CarinfTable hdr; PartNameRowTransmission rows[1]; } transmission;
    struct { CarinfTable hdr; PartNameRowClutch rows[1]; } clutch;
    struct { CarinfTable hdr; PartNameRowMuffler rows[1]; } muffler;
    struct { CarinfTable hdr; PartNameRowIntercooler rows[1]; } intercooler;
    struct { CarinfTable hdr; PartNameRowNaTuning rows[1]; } na_tuning;
    struct { CarinfTable hdr; PartNameRowTurbine rows[1]; } turbine;
    struct { CarinfTable hdr; PartNameRowWeightRed rows[1]; } weight_red;
} PartNameTable;

char *part_format_name(CarListItem *part, int short_only)
{
    unsigned char type;
    PartNameTable *tbl;
    GarageCar *car;
    struct CarDb *car_db;
    struct CarDbEntry *car_tbl;
    unsigned int name1;
    unsigned int name2;
    const char *str1;
    const char *str2;
    PartNameTable *row;

    type = part->list_type;
    tbl = (PartNameTable *)car_db_get_table(type);
    car = garage_get_car(garage_get_current_car());
    car_db = car_db_get_table(CARINF_CAR_TABLE);
    car_tbl = car_db->entries;
    name1 = car_tbl[car->code & 0xfff].model_name;
    str1 = (const char *)string_table_nth(car_db->names->tab[name1 >> 16], name1 & 0xffff) + 1;
    name2 = car_tbl[car->code & 0xfff].suffix_name;
    str2 = (const char *)string_table_nth(car_db->names->tab[name2 >> 16], name2 & 0xffff) + 1;

    switch (type) {
    case PART_RACING_MODIFICATION:
        crt_strcpy(g_gtmenu_west_part_short_buf, k_gtmenu_part_racemod_names[tbl->racing_mod.rows[part->index].name_idx]);
        break;
    case PART_BRAKES:
        crt_sprintf_gtos_alias(g_gtmenu_west_part_short_buf, "%s: %s", g_gtmenu_loc_part_brakes, g_gtmenu_loc_part_brakes + 1475);
        break;
    case PART_BRAKE_CONTROLLER:
        crt_strcpy(g_gtmenu_west_part_short_buf, g_gtmenu_loc_part_brake_ctrl);
        break;
    case PART_SUSPENSION:
        row = (PartNameTable *)((PartNameRowSuspension *)tbl + part->index);
        crt_sprintf_gtos_alias(g_gtmenu_west_part_short_buf, "%s: %s", g_gtmenu_loc_part_suspension, k_gtmenu_part_suspension_names[row->suspension.rows[0].name_idx]);
        break;
    case PART_FRONT_STABILIZER:
        row = (PartNameTable *)((PartNameRowCompact *)tbl + part->index);
        crt_sprintf_gtos_alias(g_gtmenu_west_part_short_buf, "%s: %s", g_gtmenu_loc_part_front_stab, k_gtmenu_part_stabilizer_names[row->compact.rows[0].name_idx]);
        break;
    case PART_REAR_STABILIZER:
        row = (PartNameTable *)((PartNameRowCompact *)tbl + part->index);
        crt_sprintf_gtos_alias(g_gtmenu_west_part_short_buf, "%s: %s", g_gtmenu_loc_part_rear_stab, k_gtmenu_part_stabilizer_names[row->compact.rows[0].name_idx]);
        break;
    case PART_TRANSMISSION:
        row = (PartNameTable *)((PartNameRowTransmission *)tbl + part->index);
        crt_sprintf_gtos_alias(g_gtmenu_west_part_short_buf, "%s: %s", g_gtmenu_loc_part_transmission, k_gtmenu_part_gearkit_names[row->transmission.rows[0].name_idx]);
        break;
    case PART_FLYWHEEL:
        row = (PartNameTable *)((PartNameRowCompact *)tbl + part->index);
        crt_strcpy(g_gtmenu_west_part_short_buf, k_gtmenu_part_flywheel_names[row->compact.rows[0].name_idx]);
        break;
    case PART_CLUTCH:
        row = (PartNameTable *)((PartNameRowClutch *)tbl + part->index);
        crt_sprintf_gtos_alias(g_gtmenu_west_part_short_buf, "%s: %s", g_gtmenu_loc_part_clutch, k_gtmenu_part_clutch_names[row->clutch.rows[0].name_idx]);
        break;
    case PART_DRIVE_SHAFT:
        row = (PartNameTable *)((PartNameRowCompact *)tbl + part->index);
        crt_sprintf_gtos_alias(g_gtmenu_west_part_short_buf, "%s: %s", g_gtmenu_loc_part_driveshaft, k_gtmenu_part_propshaft_names[row->compact.rows[0].name_idx]);
        break;
    case PART_MUFFLER:
        row = (PartNameTable *)((PartNameRowMuffler *)tbl + part->index);
        crt_sprintf_gtos_alias(g_gtmenu_west_part_short_buf, "%s: %s", g_gtmenu_loc_part_muffler, k_gtmenu_part_muffler_names[row->muffler.rows[0].name_idx]);
        break;
    case PART_ROM_TUNING:
        crt_strcpy(g_gtmenu_west_part_short_buf, g_gtmenu_loc_part_computer);
        break;
    case PART_PORT_POLISH:
        crt_strcpy(g_gtmenu_west_part_short_buf, g_gtmenu_loc_part_port_polish);
        break;
    case PART_INTERCOOLER:
        crt_sprintf_gtos_alias(g_gtmenu_west_part_short_buf, "%s: %s", g_gtmenu_loc_part_intercooler, k_gtmenu_part_intercooler_names[tbl->intercooler.rows[part->index].name_idx]);
        break;
    case PART_ENGINE_BALANCE:
        crt_strcpy(g_gtmenu_west_part_short_buf, g_gtmenu_us_loc_str_buf);
        break;
    case PART_NA_TUNING:
        row = (PartNameTable *)((PartNameRowNaTuning *)tbl + part->index);
        crt_sprintf_gtos_alias(g_gtmenu_west_part_short_buf, "%s: %s", g_gtmenu_loc_part_na_tune, k_gtmenu_part_na_tune_names[row->na_tuning.rows[0].name_idx]);
        break;
    case PART_TURBINE:
        row = (PartNameTable *)((PartNameRowTurbine *)tbl + part->index);
        crt_sprintf_gtos_alias(g_gtmenu_west_part_short_buf, "%s: %s", g_gtmenu_loc_part_turbo, k_gtmenu_part_turbine_names[row->turbine.rows[0].name_idx]);
        break;
    case PART_WEIGHT_REDUCTION:
        row = (PartNameTable *)((PartNameRowWeightRed *)tbl + part->index);
        crt_strcpy(g_gtmenu_west_part_short_buf, k_gtmenu_part_weight_red_names[row->weight_red.rows[0].name_idx]);
        break;
    case PART_DISPLACEMENT_INCREASE:
        crt_strcpy(g_gtmenu_west_part_short_buf, g_gtmenu_loc_part_displacement_up);
        break;
    case PART_TIRES:
        row = (PartNameTable *)((PartNameRowCompact *)tbl + part->index);
        crt_sprintf_gtos_alias(g_gtmenu_west_part_short_buf, "%s: %s", g_gtmenu_loc_part_tires, k_gtmenu_part_tire_names[row->compact.rows[0].name_idx]);
        break;
    default:
        crt_strcpy(g_gtmenu_west_part_short_buf, s_part_name_fallback);
        break;
    }
    if (short_only != 0) {
        crt_strcpy(g_gtmenu_west_part_full_buf, g_gtmenu_west_part_short_buf);
    } else {
        crt_sprintf_gtos_alias(g_gtmenu_west_part_full_buf, "%s / %s %s", g_gtmenu_west_part_short_buf, str1, str2);
    }
    return g_gtmenu_west_part_full_buf;
}
#else
extern char g_gtmenu_jp_part_label_buf[];
int car_db_get_base(void);
int part_row_get_name_ref(int table, int id, int db);

char *part_format_name(CarListItem *part, int short_only)
{
    char label_engine_balance[] = "\x97" "p\x83" "G\x83\x93\x83" "W\x83\x93\x83" "p\x83\x89\x83\x93\x83" "X\x82\xc7\x82\xe8";
    char label_brake_ctrl[] = "\x97" "p\x83" "u\x83\x8c\x81" "[\x83" "L\x83" "R\x83\x93\x83" "g\x83\x8d\x81" "[\x83\x89\x81" "[";
    char label_displacement[] = "\x97" "p\x83" "{\x83" "A\x83" "A\x83" "b\x83" "v\x83" "L\x83" "b\x83" "g";
    char label_port_polish[] = "\x97" "p\x83" "|\x81" "[\x83" "g\x83" "|\x83\x8a\x83" "b\x83" "V\x83\x85";
    int type;
    struct CarDb *table;
    void *db_base;
    unsigned int *name_refs;
    unsigned int make_key;
    unsigned int model_key;
    const char *make_str;
    const char *model_str;
    const unsigned char *part_str;

    type = part->list_type;
    table = car_db_get_table(type);
    db_base = car_db_get_base();
    name_refs = part_row_get_name_ref(type, part->index + 1, db_base);
    make_key = name_refs[0];
    make_str = (const char *)string_table_nth(table->names->tab[make_key >> 16], make_key & 0xffff) + 1;
    model_key = name_refs[1];
    model_str = (const char *)string_table_nth(table->names->tab[model_key >> 16], model_key & 0xffff) + 1;
    switch (type) {
    case PART_BRAKE_CONTROLLER:
        part_str = (const unsigned char *)label_brake_ctrl;
        break;
    case PART_DISPLACEMENT_INCREASE:
        part_str = (const unsigned char *)label_displacement;
        break;
    case PART_PORT_POLISH:
        part_str = (const unsigned char *)label_port_polish;
        break;
    case PART_ENGINE_BALANCE:
        part_str = (const unsigned char *)label_engine_balance;
        break;
    default: {
        unsigned int part_key = name_refs[2];
        part_str = string_table_nth(table->names->tab[part_key >> 16], part_key & 0xffff) + 1;
        break;
    }
    }
    if (short_only != 0) {
        if (part_str[0] == 0x97 && part_str[1] == 0x70) {
            part_str += 2;
        }
        crt_sprintf_gtos_alias(g_gtmenu_jp_part_label_buf, "%s", part_str);
    } else {
        crt_sprintf_gtos_alias(g_gtmenu_jp_part_label_buf, "%s %s%s", make_str, model_str, part_str);
    }
    return g_gtmenu_jp_part_label_buf;
}
#endif
