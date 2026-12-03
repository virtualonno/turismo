/* Save data: copies a loaded game record into place when its EDC word, which
   follows the record's first 0x6ba4 bytes, checks. */
#include "gt_crt.h"
#include "gtos_internal.h"

int calc_edc();

int game_data_unpack(int save)
{
    int ok;

    if (((int *)save)[0x6ba4 / 4] == calc_edc((void *)save, 0x6ba4)) {
        crt_memcpy((int)g_gtos_save_game_ram, save, 0x6ba8);
        ok = 1;
    } else {
        ok = 0;
    }
    return ok;
}
