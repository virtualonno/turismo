#include "gt_config.h"
#include "gtmenu_internal.h"

#if !GT_LOCALE_US
#include <sys/types.h>
#include <libetc.h>

#if GT_LOCALE_EU
extern int g_gtmenu_eu_raw_arc_base;
#endif

void sound_vsync_install(void);
void gtmenu_load_inst_bank(char *name);
#if GT_LOCALE_EU
void menu_img_open(int index);
#else
void menu_img_open(void);
#endif
void init_menu_config(void);
void load_menu_icons(void);

void car_db_reset_ptrs(void);
void car_db_load(void);
void menu_seq_init(void);
void car_logo_reset(void);
void init_menu_resource_archive(void);
void *cd_load_file_retry(char *path, void *buf, unsigned int size, unsigned int out_len);
void disp_set_mask(int on);

void gtmenu_load_resources(void)
{
#if GT_LOCALE_EU
    init_menu_config();
    g_gtmenu_eu_raw_arc_base = (int)cd_load_file_retry("menu_raw.arc", 0, 0, 0);
#else
    init_menu_config();
    g_gtmenu_raw_arc_base = (int)cd_load_file_retry("menu_raw.arc", 0, 0, 0);
#endif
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
