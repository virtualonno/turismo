#include "car_setup.h"
#include "engine_curve.h"
#include "gt_crt.h"
#include "part_table.h"
#include "gtmain_internal.h"

extern unsigned char *g_gtmain_sysdat_car_codes;

void *car_code_by_index(int car_idx)
{
    int off = car_idx * 6 + 32;
    return g_gtmain_sysdat_car_codes + off;
}

int db_find_entry_by_name(const char *name, void *data, int group, int checkFlag)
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

/* Finds a car's entry by its code in a database group; a code whose fifth letter is 'r' that is
   not found is retried as 'n' among flagged entries. */

int db_find_car_entry(int name, int db, int group)
{
    int idx;
    char code[8];

    crt_strcpy(code, name);
    idx = db_find_entry_by_name(code, db, group, 0);
    if (idx < 0 && code[4] == 'r') {
        code[4] = 'n';
        idx = db_find_entry_by_name(code, db, group, 1);
    }
    return idx;
}

/* The index of the car whose code is code, or -1. */

int find_car_index_by_code(int code)
{
    int count;
    int i;

    count = car_count();
    for (i = 0; i < count; i++) {
        if (strcmp(code, car_code_by_index(i)) == 0) {
            return i;
        }
    }
    return -1;
}

void *copy_car_base_spec(CarSpec *dst, const void *src)
{
    return crt_memcpy(dst, src, sizeof(CarSpec));
}

unsigned int k_gtmain_part_cmd_adjustment[7] = { 0x01000057, 0x01000488, 0x01000889, 0x01500c45, 0x01003d18, 0x0100407c, 0x00000000 };
unsigned int k_gtmain_part_cmd_brakes[4] = { 0x01000060, 0x01000461, 0x01000863, 0x00000000 };
unsigned int k_gtmain_part_cmd_clutch[7] = { 0x0200002b, 0x0200042c, 0x02000864, 0x02000c65, 0x01001033, 0x0100148b, 0x00000000 };
unsigned int k_gtmain_part_cmd_flywheel[5] = { 0x0200002b, 0x0200042c, 0x02000864, 0x02000c65, 0x00000000 };
unsigned int k_gtmain_part_cmd_gearbox[2] = { 0x0100002a, 0x00000000 };
unsigned int k_gtmain_part_cmd_lightweight[2] = { 0x0210005a, 0x00000000 };
unsigned int k_gtmain_part_cmd_driveshaft[4] = { 0x0200002c, 0x02000464, 0x02000865, 0x00000000 };
unsigned int k_gtmain_part_cmd_racing_mod[6] = { 0x01100014, 0x01100816, 0x0110100c, 0x02101c5a, 0x01001862, 0x00000000 };
unsigned int k_gtmain_part_cmd_suspension[11] = { 0x01000072, 0x01000476, 0x01000874, 0x01000c78, 0x01001070, 0x0100147e, 0x01001882, 0x01001c80, 0x01002084, 0x0100247c, 0x00000000 };
unsigned int k_gtmain_part_cmd_tires[5] = { 0x01900086, 0x01900087, 0x01a0086a, 0x01a0086b, 0x00000000 };
static unsigned int k_gtmain_part_cmd_tire_compound[21] = {
    16777356, 16778374, 20973850, 20983084, 24137870, 25203888, 25223363, 23145724, 20013406,
    20019556, 16879757, 16880775, 21076259, 21085493, 24240287, 25306326, 25325801, 23248137,
    20115818, 20121968, 0,
};
static unsigned int k_gtmain_part_cmd_tire_load[7] = { 16777322, 16778342, 16779368, 16780395, 16781415, 16782441, 0 };

enum {
    GTMAIN_PART_CMD_COPY_U8 = 0,
    GTMAIN_PART_CMD_COPY_U16 = 1,
    GTMAIN_PART_CMD_COPY_U32 = 2,
    GTMAIN_PART_CMD_COPY_6B = 3,
    GTMAIN_PART_CMD_COPY_NOP = 4,
    GTMAIN_PART_CMD_COPY_12B = 5,
    GTMAIN_PART_CMD_COPY_13B = 6,
    GTMAIN_PART_CMD_COPY_17B = 7,
    GTMAIN_PART_CMD_COPY_19B = 8,
    GTMAIN_PART_CMD_TIRE_COMPOUND = 9,
    GTMAIN_PART_CMD_TIRE_LOAD = 10
};

void apply_part_commands(char *spec, char *part_data, unsigned int *cmds, struct DbHdr *db)
{
    while (*cmds != 0) {
        unsigned int cmd = *cmds;
        char *dst = spec + (cmd & 0x3ff);
        char *src = part_data + ((cmd >> 10) & 0x3ff);
        if ((cmd >> 24) == 1) {
            int len;
            switch ((cmd >> 20) & 0xf) {
            case GTMAIN_PART_CMD_COPY_U8:
                *dst = *src;
                len = 1;
                break;
            case GTMAIN_PART_CMD_COPY_U16:
                *(unsigned short *)dst = *(unsigned short *)src;
                len = 2;
                break;
            case GTMAIN_PART_CMD_COPY_U32:
                *(unsigned int *)dst = *(unsigned int *)src;
                len = 4;
                break;
            case GTMAIN_PART_CMD_COPY_6B:
                len = 6;
                break;
            case GTMAIN_PART_CMD_COPY_12B:
                len = 12;
                break;
            case GTMAIN_PART_CMD_COPY_13B:
                len = 13;
                break;
            case GTMAIN_PART_CMD_COPY_17B:
                len = 17;
                break;
            case GTMAIN_PART_CMD_COPY_19B:
                len = 19;
                break;
            case GTMAIN_PART_CMD_TIRE_COMPOUND:
            {
                int idx;
                unsigned int *sub;
                sub = k_gtmain_part_cmd_tire_compound;
                idx = 36;
                goto do_sub;
            case GTMAIN_PART_CMD_TIRE_LOAD:
                idx = 37;
                sub = k_gtmain_part_cmd_tire_load;
            do_sub:
                {
                    struct Tab *tab = (struct Tab *)((char *)db + db->ents[idx].off);
                    int stride = tab->stride;
                    apply_part_commands(spec, tab->data + (*(short *)src - 1) * stride, sub, db);
                }
            }
            case GTMAIN_PART_CMD_COPY_NOP:
            default:
                len = 0;
                break;
            }
            if (len >= 5) {
                crt_memcpy(dst, src, len);
            }
        } else {
            unsigned int mult = *(unsigned char *)src;
            if (((cmd >> 20) & 0xf) == GTMAIN_PART_CMD_COPY_U8) {
                *(unsigned char *)dst = (unsigned int)(*(unsigned char *)dst * mult) / 100;
            } else {
                *(unsigned short *)dst = (unsigned int)(*(unsigned short *)dst * mult) / 100;
            }
        }
        cmds++;
    }
}
