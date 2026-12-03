/* Setting file: 0 when its stored EDC agrees with its contents, -1 when not. */
#include "setting.h"
#include "gtmain_internal.h"

int setting_verify_edc(struct SettingData *settings)
{
    return 0 - (unsigned char)((settings->edc ^ calc_edc(settings, 0x3860)) != 0);
}

