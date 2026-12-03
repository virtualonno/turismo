/* Stores the tuned car and its typed name into a slot of the car-setting
 * save data. */
#include "gt_crt.h"
#include "setting.h"
#include "gtmain_internal.h"


/* The tuned car as copied into a setting; it begins with the car id. */
struct SettingCar {
    char bytes[0x60];
};

static void mc_setting_save(char *save, int slot)
{
    struct SettingEntry *settings = (struct SettingEntry *)(save + 0x200);

    *(struct SettingCar *)settings[slot].data = *(struct SettingCar *)g_gtmain_tune_car_record_ptr;
    crt_strcpy(settings[slot].name, g_gtmain_setting_name_input_buf);
    settings[slot].used = 1;
}
asm("\t.globl\tsetting_store_slot\nsetting_store_slot = mc_setting_save\n");
