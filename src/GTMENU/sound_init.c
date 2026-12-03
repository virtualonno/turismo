#include "gtmenu_internal.h"

extern int bgm_current;

void gtmenu_sound_init(void)
{
    gtmenu_sound_clear();
    gtmenu_seq_driver_init();
    spu_set_reverb_preset(4);
    spu_set_reverb_enable(1);
    spu_set_reverb_vol(0x1520, 0x1520);
    spu_set_tick_rate_gtmenu(0x3c);
    gtmenu_seq_set_rate(0x3c);
    bgm_current = -1;
    *(short *)&bgm_volume = 0x3fff;
    *(short *)&se_volume = 0x3fff;
}
