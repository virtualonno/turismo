#include "gt_config.h"
#if GT_LOCALE_US
#include "garage_save.h"
extern char g_gtmenu_us_save_payload[];
void save_unpack_car_ids(GarageSave *save);
void *crt_memcpy(void *dst, const void *src, unsigned int n);

void apply_loaded_save_us(int save_buf)
{
    int payload;

    payload = (int)g_gtmenu_us_save_payload;
    crt_memcpy(payload, save_buf, 0x6ba8);
    save_unpack_car_ids((GarageSave *)payload);
}
#endif
