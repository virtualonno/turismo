#include "setting.h"
#include "gt_crt.h"
#include "gtos_internal.h"

void setting_delete_slot(struct SettingData *settings, int slot)
{
    int i;
    struct SettingEntry *entries = settings->entries;

    for (i = 0; i < SETTING_SLOTS; i++) {
        if (i == slot) {
            entries[i].used = 0;
        }
        if (i > slot) {
            entries[i - 1] = entries[i];
            entries[i].used = 0;
        }
    }
}

struct CarSetting {
    char bytes[96];
};


void setting_store_slot(struct SettingData *settings, int slot)
{
    struct SettingEntry *entries = settings->entries;

    *(struct CarSetting *)entries[slot].data = *(struct CarSetting *)g_gtos_current_car_setting_ptr;
    crt_strcpy(entries[slot].name, g_gtos_setting_name_buf);
    entries[slot].used = 1;
}

int setting_slot_valid(int item)
{
    return (unsigned char)(item < SETTING_SLOTS);
}

#ifndef VERSION_US
#include <sys/types.h>
#include <stdio.h>
#include <string.h>
#include "setting.h"

extern int g_gtos_current_car_setting_ptr;

int setting_load_slot(struct SettingData *settings, int index)
{
    if (index < SETTING_SLOTS) {
        const struct SettingEntry *entries = settings->entries;
        memcpy((void *)g_gtos_current_car_setting_ptr, entries[index].data, sizeof(entries[index].data));
        printf("====================== setting %d loaded =========================\n", index);
        return 1;
    } else {
        return 0;
    }
}
#endif
