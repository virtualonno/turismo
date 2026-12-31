#include "gt_config.h"
#include "../gtmenu_internal.h"
#include "../gtmenu_domain_decls.h"
#include "../gtmenu_data_externs.h"
#if GT_LOCALE_US
#include <sys/types.h>
#include <libetc.h>


void gtmenu_load_files(void)
{
    init_menu_config();
    g_gtmenu_us_raw_arc_base = (int)cd_load_file_retry("menu_raw.arc", 0, 0, 0);
    init_menu_resource_archive();
    menu_seq_init();
    menu_img_open(*(unsigned char *)&g_gtmenu_lang_unit_mode);
    gtmenu_load_inst_bank((int)"gt.ins");
    sound_vsync_install();
    car_db_reset_ptrs();
    car_db_load();
    VSync(0);
    disp_set_mask(0);
    load_menu_icons();
    car_logo_reset();
}
#endif
