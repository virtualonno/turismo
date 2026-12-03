#include <sys/types.h>
#include <stdio.h>
#include "gtmain_internal.h"

extern unsigned char k_gtmain_tune_suspension_cat_ids[];
extern unsigned char k_gtmain_tune_engine_cat_ids[];
extern unsigned char k_gtmain_tune_drivetrain_cat_ids[];
extern unsigned char k_gtmain_tune_aspiration_cat_ids[];
extern unsigned char g_gtmain_tune_group0_mask;
extern unsigned char g_gtmain_tune_group1_mask;
extern unsigned char g_gtmain_tune_group2_mask;
extern unsigned char g_gtmain_tune_group3_mask;
int part_mask(unsigned char *categories, int count);

void set_part_masks(void)
{
    g_gtmain_tune_group0_mask = part_mask(k_gtmain_tune_suspension_cat_ids, 6);
    g_gtmain_tune_group1_mask = part_mask(k_gtmain_tune_engine_cat_ids, 3);
    g_gtmain_tune_group2_mask = part_mask(k_gtmain_tune_drivetrain_cat_ids, 4);
    g_gtmain_tune_group3_mask = part_mask(k_gtmain_tune_aspiration_cat_ids, 2);
}

void set_car_part(int category, int part)
{
    int offset;

    *(short *)(*(int *)(char *)&g_gtmain_tune_car_record_ptr + (k_gtmain_car_part_slot_offsets - 15)[category]) = part;
    if (category != 0x1b) {
        if (category == 0x23) {
            offset = k_gtmain_car_part_slot_offsets[12];
            *(short *)(*(int *)(char *)&g_gtmain_tune_car_record_ptr + offset) = 0;
        }
    } else {
        offset = k_gtmain_car_part_slot_offsets[20];
        *(short *)(*(int *)(char *)&g_gtmain_tune_car_record_ptr + offset) = 0;
    }
}

extern unsigned char k_gtmain_car_part_slot_offsets[];
struct CarParts;
extern struct CarParts *g_gtmain_tune_car_record_ptr;
extern int g_gtmain_tune_owned_parts_ptr;
extern char g_gtmain_car_param_db_buf[];
int gtmain_part_fits_car(int car_id, int category, int part, int db);
int part_owned_bits(int owned, int category);

int check_part(char *setting, int category)
{
    unsigned short part;
    int owned;
    int bit;
    int have;
    int result;
    int byte;

    if (((unsigned char *)g_gtmain_tune_car_record_ptr)[0x5f] != 0 && category != 0x22)
        return 0;
    part = *(unsigned short *)(setting + (k_gtmain_car_part_slot_offsets - 15)[category]);
    if (part == 0)
        return 0;
    owned = part_owned_bits(g_gtmain_tune_owned_parts_ptr, category);
    bit = part - 1;
    byte = *(unsigned char *)(owned + (bit >> 3));
    have = byte & (1 << (bit & 7));
    printf("\t    check a parts : type %d --- <%d> :", category, part);
    if (!have) {
        printf(" no item\n");
        result = -2;
    } else if (gtmain_part_fits_car(*(unsigned short *)g_gtmain_tune_car_record_ptr & 0xfff, category, part, (int)g_gtmain_car_param_db_buf) == 0) {
        printf(" can't equipment!!! \n");
        result = -3;
    } else {
        printf("\n");
        result = 0;
    }
    return result;
}
