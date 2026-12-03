/* Setting file: stores the EDC of its contents. */
#include "setting.h"
#include "gtmain_internal.h"

void setting_update_edc(struct SettingData *settings)
{
    settings->edc = calc_edc(settings, 0x3860);
}
