#include "gt_config.h"
#include "../gtmenu_internal.h"
#include "../gtmenu_domain_decls.h"
#include "../gtmenu_data_externs.h"

#if !GT_LOCALE_US
#include <sys/types.h>
#include <libetc.h>


#if GT_LOCALE_EU
#define GTMENU_RAW_ARC_BASE g_gtmenu_eu_raw_arc_base
#else
#define GTMENU_RAW_ARC_BASE g_gtmenu_raw_arc_base
#endif

void gtmenu_load_resources(void)
{
    init_menu_config();
    GTMENU_RAW_ARC_BASE = (int)cd_load_file_retry("menu_raw.arc", 0, 0, 0);
    init_menu_resource_archive();
    menu_seq_init();
#if GT_LOCALE_EU
    menu_img_open(*(unsigned char *)&g_gtmenu_lang_unit_mode);
    gtmenu_load_inst_bank((int)"gt.ins");
    sound_vsync_install();
#else
    menu_img_open();
    gtmenu_load_inst_bank((int)"gt.ins");
    sound_vsync_install();
#endif
    car_db_reset_ptrs();
    car_db_load();
    VSync(0);
    disp_set_mask(0);
    load_menu_icons();
    car_logo_reset();
}
#endif

int ui_pulse_wave(int phase)
{
    int wave;

    wave = 0xff - (phase & 0x1ff);
    if (wave < 0) {
        wave = 0 - wave;
    }
    return wave;
}
