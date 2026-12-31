#include "gt_config.h"
#include <sys/types.h>
#include <stdio.h>
#include "car/car_record.h"
#include "tuning/setting.h"
#include "../gtmain_internal.h"
#include "font/font_glyph.h"
#include "font/kanji_glyph_cache.h"
#include "graphics/ordering_table.h"
#include "ui/ui_decls.h"
#include "../gtmain_domain_decls.h"

int setting_load_slot(struct SettingData *data, int slot)
{
    struct SettingEntry *slots;
    if (slot < SETTING_SLOTS) {
        slots = data->entries;
        *g_gtmain_tune_car_record_ptr = *(struct CarParts *)slots[slot].data;
        printf("====================== setting %d loaded =========================\n", slot);
        return 1;
    }
    return 0;
}

/* Setting file: stores the EDC of its contents. */
void setting_update_edc(struct SettingData *settings)
{
    settings->edc = calc_edc((unsigned char *)settings, 0x3860);
}

/* Setting file: 0 when its stored EDC agrees with its contents, -1 when not. */
int setting_verify_edc(struct SettingData *settings)
{
    return 0 - (unsigned char)((settings->edc ^ calc_edc((unsigned char *)settings, 0x3860)) != 0);
}

#include "tuning/setting_list_draw_status.inc"
