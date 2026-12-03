#include "gtmenu_internal.h"
#include "garage_save.h"

#ifndef VERSION_US
extern char g_gtmenu_save_payload[];
void save_unpack_car_ids(GarageSave *save);
void *crt_memcpy(void *dst, const void *src, unsigned int n);

void save_load_buffer(int save_buf)
{
    int payload;

    payload = (int)g_gtmenu_save_payload;
    crt_memcpy(payload, save_buf, 0x6ba8);
    save_unpack_car_ids(payload);
}
#endif
