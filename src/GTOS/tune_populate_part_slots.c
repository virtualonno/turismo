#include "car_record.h"
#include <sys/types.h>
#include <stdio.h>
#include "gtos_internal.h"

#if defined(VERSION_US)
#define CURRENT_CAR g_gtmain_us_current_car_ptr
#define OWNED_PARTS g_gtmain_us_owned_parts_ptr
#define PART_DATA g_gtos_us_shared_scratch_buf
#define PART_COUNT car_db_section_count
#elif defined(VERSION_EU)
#define CURRENT_CAR g_gtmain_eu_current_car_ptr
#define OWNED_PARTS g_gtmain_eu_owned_parts_ptr
#define PART_DATA g_gtos_eu_shared_scratch_buf
#define PART_COUNT car_db_section_count
#else
#define CURRENT_CAR g_gtos_current_car_setting_ptr
#define OWNED_PARTS g_gtmain_jp_owned_parts_ptr
#define PART_DATA g_gtos_jp_shared_scratch_buf
#define PART_COUNT car_db_section_count
#endif

#define DEFAULT_LABEL k_gtmain_empty_text_label
extern signed char k_gtmain_tire_compound_slot_order[12];
#define PART_ORDER k_gtmain_tire_compound_slot_order
extern int CURRENT_CAR;
extern int OWNED_PARTS;
extern char PART_DATA[];
extern int PART_COUNT(int category);

struct PartSlotState {
    unsigned char flags;
    char *label;
};
struct PartSlot {
    short part;
    char *label;
};

void tune_populate_part_slots(struct PartSlotState *state, struct PartSlot *slots, int slotCount, int category)
{
    int i;
    int car;
    int count;
    char name[256];
    unsigned char *owned;
    int type;
    int slot;

    car = *(unsigned short *)CURRENT_CAR & 0xfff;
    for (i = 0; i < slotCount; i++) {
        state[i].flags |= 0x40;
        slots[i].part = 0;
        slots[i].label = DEFAULT_LABEL;
    }
    state[0].flags &= 0x3f;
    if (((struct CarParts *)CURRENT_CAR)->special_model) {
        printf("special model : disable 0\n");
        state[0].flags |= 0x40;
    }
    owned = (unsigned char *)part_owned_bits(OWNED_PARTS, category);
    count = PART_COUNT(category);
    for (i = 1; i <= count; i++) {
        if (gtmain_part_fits_car(car, category, i, (struct DbHdr *)PART_DATA))
            goto havePart;
    }
    printf("not exist : disable 0\n");
    state[0].flags |= 0x40;
havePart:
    for (i = 1; i <= count; i++) {
        int byte = owned[(i - 1) >> 3];
        int mask = 1 << ((i - 1) & 7);
        if (byte & mask) {
            type = part_stage(category, i, PART_DATA);
#if !defined(VERSION_US) && !defined(VERSION_EU)
            get_part_name(category, i, name);
#endif
            slot = type + 1;
            if (gtmain_part_fits_car(*(unsigned short *)CURRENT_CAR & 0xfff, category, i, (struct DbHdr *)PART_DATA)) {
#if defined(VERSION_US) || defined(VERSION_EU)
                printf("ENABLE  number<%-3.3d> type<%d> name<%s>\n", i, type, "test");
#else
                printf("ENABLE  number<%-3.3d> type<%d> name<%s>\n", i, type, name);
#endif
                if ((slot < slotCount) & (slot > 0)) {
                    int index = category == PART_TABLE_TIRES ? PART_ORDER[slot] : slot;
                    slots[index].part = i;
                    state[index].flags &= 0x3f;
                }
            } else {
                printf("        number<%-3.3d> type<%d> name<%s>\n", i, type, name);
            }
        }
    }
}
