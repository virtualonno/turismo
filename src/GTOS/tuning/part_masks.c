#include "gt_config.h"
#include "car/car_record.h"
#include "parts/part_table.h"
#include <sys/types.h>
#include <stdio.h>
#include "../gtos_internal.h"
#include "tuning/car_setup.h"
#include "../gtos_data_externs.h"


static void update_part_masks(void)
{
    g_gtos_default_part_mask_0 = part_mask(k_gtmain_tune_suspension_cat_ids, 6);
    g_gtos_default_part_mask_1 = part_mask(k_gtmain_tune_engine_cat_ids, 3);
    g_gtos_default_part_mask_2 = part_mask(k_gtmain_tune_drivetrain_cat_ids, 4);
    g_gtos_default_part_mask_3 = part_mask(k_gtmain_tune_aspiration_cat_ids, 2);
}


static void gtos_set_car_part(int category, int part)
{
    int offset;

    ((short *)(*(int *)(char *)&g_gtos_current_car_setting_ptr + (k_gtmain_car_part_slot_offsets - 15)[category]))[0] = part;
    if (category != 0x1b) {
        if (category == 0x23) {
            offset = k_gtmain_car_part_slot_offsets[12];
            ((short *)(*(int *)(char *)&g_gtos_current_car_setting_ptr + offset))[0] = 0;
        }
    } else {
        offset = k_gtmain_car_part_slot_offsets[20];
        ((short *)(*(int *)(char *)&g_gtos_current_car_setting_ptr + offset))[0] = 0;
        return;
    }
}


int check_part(char *setting, int category)
{
    int result;
    unsigned short part;
    unsigned char *owned;
    int bit;
    int have;

    if (((struct CarParts *)g_gtos_current_car_setting_ptr)->special_model == 0 || category == PART_TABLE_TIRES) {
        part = ((unsigned short *)(setting + (k_gtmain_car_part_slot_offsets - 15)[category]))[0];
        if (part != 0) {
            owned = (unsigned char *)part_owned_bits(g_gtmain_jp_owned_parts_ptr, category);
            bit = part - 1;
            have = owned[bit >> 3] & (1 << (bit & 7));
            printf("\t    check a parts : type %d --- <%d> :", category, part);
#if GT_LOCALE_US
#define PART_MASKS_CARINF_DB g_gtos_us_shared_scratch_buf
#elif GT_LOCALE_EU
#define PART_MASKS_CARINF_DB g_gtos_eu_shared_scratch_buf
#else
#define PART_MASKS_CARINF_DB g_gtos_jp_shared_scratch_buf
#endif
            if (!have) {
                printf(" no item\n");
                result = -2;
            } else if (!gtmain_part_fits_car(*(unsigned short *)g_gtos_current_car_setting_ptr & 0xfff, category, part, (struct DbHdr *)PART_MASKS_CARINF_DB)) {
                printf(" can't equipment!!! \n");
                result = -3;
            } else {
                printf("\n");
                result = 0;
            }
        } else {
            result = 0;
        }
    } else {
        result = 0;
    }
    return result;
}
