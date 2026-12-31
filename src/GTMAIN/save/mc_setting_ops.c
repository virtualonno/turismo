#include "gt_config.h"
#include "car/car_record.h"
#include "gt_crt.h"
#include "tuning/setting.h"
#include "../gtmain_internal.h"

void mc_setting_delete(struct SettingData *settings, int slot)
{
    int i;
    struct SettingEntry *entries = settings->entries;

    for (i = 0; i < 120; i++) {
        if (i == slot) {
            entries[i].used = 0;
        }
        if (i > slot) {
            entries[i - 1] = entries[i];
            entries[i].used = 0;
        }
    }
}
#if GT_LOCALE_US

#endif
#if GT_LOCALE_EU

#endif
#if GT_LOCALE_JP

#endif

/* Stores the tuned car and its typed name into a slot of the car-setting
 * save data. */

void setting_store_slot(struct SettingData *save, int slot)
{
    struct SettingEntry *settings = save->entries;

    *(struct CarParts *)settings[slot].data = *g_gtmain_tune_car_record_ptr;
    crt_strcpy(settings[slot].name, g_gtmain_setting_name_input_buf);
    settings[slot].used = 1;
}
