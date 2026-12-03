#include "gt_crt.h"
#include "gtos_internal.h"

/* Save data: copies a loaded game record into place when its EDC word, which
   follows the record's first 0x6ba4 bytes, checks. */

unsigned int calc_edc(const unsigned char *buf, unsigned int len);

int game_data_unpack(int save)
{
    int ok;

    if (((unsigned int *)save)[0x6ba4 / 4] == calc_edc((const unsigned char *)save, 0x6ba4)) {
        crt_memcpy((int)g_gtos_save_game_ram, save, 0x6ba8);
        ok = 1;
    } else {
        ok = 0;
    }
    return ok;
}

extern int g_gtos_save_game_edc;

int game_data_pack(int dst_buf)
{
    int save_ram;

    save_ram = (int)g_gtos_save_game_ram;
    g_gtos_save_game_edc = calc_edc(save_ram, 0x6ba4);
    crt_memcpy(dst_buf, save_ram, 0x6ba8);
    return 0x6ba8;
}
