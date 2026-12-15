#include "gt_config.h"
#include "gtos_internal.h"

#if GT_LOCALE_US
#define CURRENT_CAR g_gtmain_us_current_car_ptr
#define OWNED_PARTS g_gtmain_us_owned_parts_ptr
#define PART_DATA g_gtos_us_shared_scratch_buf
#define PART_COUNT car_db_section_count
#elif GT_LOCALE_EU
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

extern int CURRENT_CAR;
extern int OWNED_PARTS;
extern char PART_DATA[];
extern int PART_COUNT(int category);

int part_mask(unsigned char *categories, int count)
{
    /* preserves original 8-byte stack frame padding */
    char scratch[8];
    int car = *(unsigned short *)CURRENT_CAR & 0xfff;
    int i = 0;
    int mask = 0;

    if (count > 0) {
        int bit = 1 << count;
        unsigned char *cursor = categories;
        do {
            int part = 1;
            int category = *cursor;
            int limit;

            part_owned_bits(OWNED_PARTS, category);
            limit = PART_COUNT(category);
            for (; part <= limit; part++) {
                if (gtmain_part_fits_car(car, category, part, (struct DbHdr *)PART_DATA)) {
                    mask |= bit;
                    break;
                }
            }
            mask >>= 1;
            ++i;
            ++cursor;
        } while (i < count);
    }
    return mask;
}
