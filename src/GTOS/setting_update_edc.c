#include "setting.h"

unsigned int calc_edc(const unsigned char *buf, unsigned int len);

void setting_update_edc(struct SettingData *settings)
{
    settings->edc = calc_edc((const unsigned char *)settings, 0x3860);
}

int setting_verify_edc(struct SettingData *settings)
{
    return 0 - (unsigned char)((settings->edc ^ calc_edc((const unsigned char *)settings, 0x3860)) != 0);
}
