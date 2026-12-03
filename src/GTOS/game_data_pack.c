#include "gt_crt.h"
#include "gtos_internal.h"

extern int g_gtos_save_game_edc;
unsigned int calc_edc(const unsigned char *buf, unsigned int len);

int game_data_pack(int dst_buf)
{
    int save_ram;

    save_ram = (int)g_gtos_save_game_ram;
    g_gtos_save_game_edc = calc_edc(save_ram, 0x6ba4);
    crt_memcpy(dst_buf, save_ram, 0x6ba8);
    return 0x6ba8;
}
