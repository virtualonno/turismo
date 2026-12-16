#ifndef GTMENU_CAR_DB_H
#define GTMENU_CAR_DB_H
#include "gt_config.h"

/* The car database (car_db_get_table(13)): a names table and one entry per car. An entry
   begins with its car code, the maker's letter first; drivetrain is 0..4 for FR, FF, 4WD,
   MR, RR. A name is a table number in the high half and a string number in the low half.
   Length is in mm, displacement in cc, power in ps; suspension[0] is the front. The Western
   builds index their own name tables where Japan keeps names. */
struct CarNames {
    int count;
    unsigned char *tab[1];
};

struct CarDbEntryWest {
    char code[16];
    unsigned char pad_0[74];
    unsigned short mass;
    unsigned char pad_1[46];
    unsigned char drivetrain;
    unsigned char pad_2[249];
    int price;
    unsigned int model_name;
    unsigned int suffix_name;
    unsigned char pad_3[4];
    unsigned short length;
    unsigned short displacement;
    unsigned short power;
    unsigned short power_rpm;
    unsigned short torque;
    unsigned short torque_rpm;
    signed char dealer_code;
    unsigned char flag;
    unsigned char pad_13[1];
    unsigned char aspiration;
    unsigned char valvetrain;
    unsigned char engine_layout;
    unsigned char suspension[2];
};

struct CarDbEntryJp {
    char code[16];
    unsigned char pad_4[74];
    unsigned short mass;
    unsigned char pad_5[46];
    unsigned char drivetrain;
    unsigned char pad_6[249];
    int price;
    unsigned char pad_7[4];
    unsigned int model_name;
    unsigned char pad_8[4];
    unsigned int suffix_name;
    unsigned int aspiration_name;
    unsigned int valvetrain_name;
    unsigned int suspension_name[2];
    unsigned int engine_layout_name;
    unsigned char pad_9[4];
    unsigned short length;
    unsigned short displacement;
    unsigned short power;
    unsigned short power_rpm;
    unsigned short torque;
    unsigned short torque_rpm;
    signed char dealer_code;
    unsigned char flag;
    unsigned char pad_10[2];
};

#if GT_LOCALE_WEST
typedef struct CarDbEntryWest CarDbEntry;
#else
typedef struct CarDbEntryJp CarDbEntry;
#endif

struct CarDb {
    unsigned char pad_11[14];
    unsigned short count;
    struct CarNames *names;
    unsigned char pad_12[4];
    CarDbEntry entries[1];
};

struct CarDb *car_db_get_table(int idx);
unsigned char *string_table_nth(unsigned char *, int);

static __inline__ const char *car_name_string(struct CarDb *db, unsigned int key)
{
    return (const char *)string_table_nth(db->names->tab[key >> 16], key & 0xffff) + 1;
}

extern unsigned short car_db_find_by_code(char *name);

#endif
