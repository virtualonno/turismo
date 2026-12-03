#include "gt_crt.h"
#include "setting.h"
#include "gtmain_internal.h"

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
#ifdef VERSION_US

#endif
#ifdef VERSION_EU

#endif
#if !defined(VERSION_US) && !defined(VERSION_EU)

#endif

/* Stores the tuned car and its typed name into a slot of the car-setting
 * save data. */

/* The tuned car as copied into a setting; it begins with the car id. */
struct SettingCar {
    char bytes[0x60];
};

void setting_store_slot(char *save, int slot)
{
    struct SettingEntry *settings = (struct SettingEntry *)(save + 0x200);

    *(struct SettingCar *)settings[slot].data = *(struct SettingCar *)g_gtmain_tune_car_record_ptr;
    crt_strcpy(settings[slot].name, g_gtmain_setting_name_input_buf);
    settings[slot].used = 1;
}
