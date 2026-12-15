#include "gt_config.h"
#include <sys/types.h>
#include <stdio.h>
#if !GT_LOCALE_US
#include <string.h>
#endif
#include "setting.h"
#include "gt_crt.h"
#include "gtos_internal.h"

void mc_setting_delete(struct SettingData *settings, int slot)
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

int setting_load_slot(struct SettingData *settings, int index)
{
    if (index < SETTING_SLOTS) {
        const struct SettingEntry *entries = settings->entries;
#if GT_LOCALE_US
        *(struct CarSetting *)g_gtos_current_car_setting_ptr = *(const struct CarSetting *)entries[index].data;
#else
        memcpy((void *)g_gtos_current_car_setting_ptr, entries[index].data, sizeof(entries[index].data));
#endif
        printf("====================== setting %d loaded =========================\n", index);
        return 1;
    } else {
        return 0;
    }
}

unsigned int calc_edc(const unsigned char *buf, unsigned int len);

void setting_update_edc(struct SettingData *settings)
{
    settings->edc = calc_edc((const unsigned char *)settings, 0x3860);
}

int setting_verify_edc(struct SettingData *settings)
{
    return 0 - (unsigned char)((settings->edc ^ calc_edc((const unsigned char *)settings, 0x3860)) != 0);
}

#include "setting_list_draw_status.inc"
