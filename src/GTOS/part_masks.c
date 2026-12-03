#include <sys/types.h>
#include <stdio.h>
#include "gtos_internal.h"

extern unsigned char k_gtmain_tune_suspension_cat_ids[];
extern unsigned char k_gtmain_tune_engine_cat_ids[];
extern unsigned char k_gtmain_tune_drivetrain_cat_ids[];
extern unsigned char k_gtmain_tune_aspiration_cat_ids[];
extern unsigned char g_gtos_default_part_mask_0;
extern unsigned char g_gtos_default_part_mask_1;
extern unsigned char g_gtos_default_part_mask_2;
extern unsigned char g_gtos_default_part_mask_3;

static void update_part_masks(void)
{
    g_gtos_default_part_mask_0 = part_mask(k_gtmain_tune_suspension_cat_ids, 6);
    g_gtos_default_part_mask_1 = part_mask(k_gtmain_tune_engine_cat_ids, 3);
    g_gtos_default_part_mask_2 = part_mask(k_gtmain_tune_drivetrain_cat_ids, 4);
    g_gtos_default_part_mask_3 = part_mask(k_gtmain_tune_aspiration_cat_ids, 2);
}

extern int k_gtos_part_cat23_setting_off;
extern int k_gtos_part_paired_setting_off;

static void gtos_set_car_part(int category, int part)
{
    int offset;

    *(short *)(*(int *)(char *)&g_gtos_current_car_setting_ptr + *(unsigned char *)((int)&k_gtmain_car_part_field_offsets + category)) = part;
    if (category != 0x1b) {
        if (category == 0x23) {
            offset = *(unsigned char *)&k_gtos_part_cat23_setting_off;
            *(short *)(*(int *)(char *)&g_gtos_current_car_setting_ptr + offset) = 0;
        }
    } else {
        offset = *(unsigned char *)&k_gtos_part_paired_setting_off;
        *(short *)(*(int *)(char *)&g_gtos_current_car_setting_ptr + offset) = 0;
        return;
    }
}

extern int g_gtmain_jp_owned_parts_ptr;
#if defined(VERSION_US)
extern char g_gtos_us_shared_scratch_buf[];
#elif defined(VERSION_EU)
extern char g_gtos_eu_shared_scratch_buf[];
#else
extern char g_gtos_jp_shared_scratch_buf[];
#endif

int check_part(unsigned char *setting, int category)
{
    int result;
    unsigned short part;
    unsigned char *owned;
    int bit;
    int have;

    if (((unsigned char *)g_gtos_current_car_setting_ptr)[0x5f] == 0 || category == 0x22) {
        part = *(unsigned short *)(setting + ((unsigned char *)&k_gtmain_car_part_field_offsets)[category]);
        if (part != 0) {
            owned = (unsigned char *)part_owned_bits(g_gtmain_jp_owned_parts_ptr, category);
            bit = part - 1;
            have = owned[bit >> 3] & (1 << (bit & 7));
            printf("\t    check a parts : type %d --- <%d> :", category, part);
            if (!have) {
                printf(" no item\n");
                result = -2;
#if defined(VERSION_US)
            } else if (!gtmain_part_fits_car(*(unsigned short *)g_gtos_current_car_setting_ptr & 0xfff, category, part, (struct DbHdr *)g_gtos_us_shared_scratch_buf)) {
#elif defined(VERSION_EU)
            } else if (!gtmain_part_fits_car(*(unsigned short *)g_gtos_current_car_setting_ptr & 0xfff, category, part, (struct DbHdr *)g_gtos_eu_shared_scratch_buf)) {
#else
            } else if (!gtmain_part_fits_car(*(unsigned short *)g_gtos_current_car_setting_ptr & 0xfff, category, part, (struct DbHdr *)g_gtos_jp_shared_scratch_buf)) {
#endif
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
