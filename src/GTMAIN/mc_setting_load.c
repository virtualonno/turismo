#include <sys/types.h>
#include <stdio.h>
#include "gtmain_internal.h"

int setting_load_slot(char *data, int slot)
{
    struct setting { char bytes[96]; };
    struct slot { char prefix[18]; struct setting setting; char suffix[2]; };
    struct slot *slots;
    if (slot < 120) {
        slots = (struct slot *)(data + 512);
        *(struct setting *)g_gtmain_tune_car_record_ptr = slots[slot].setting;
        printf("====================== setting %d loaded =========================\n", slot);
        return 1;
    }
    return 0;
}

/* Setting file: stores the EDC of its contents. */
#include "setting.h"
#include "gtmain_internal.h"

void setting_update_edc(struct SettingData *settings)
{
    settings->edc = calc_edc(settings, 0x3860);
}

/* Setting file: 0 when its stored EDC agrees with its contents, -1 when not. */
#include "setting.h"
#include "gtmain_internal.h"

int setting_verify_edc(struct SettingData *settings)
{
    return 0 - (unsigned char)((settings->edc ^ calc_edc(settings, 0x3860)) != 0);
}

#include "setting_list_draw_status.inc"
