#include "input/pad_mgr.h"
#include "../gtmain_internal.h"
#include "font/font_decls.h"


void init_pad_config(unsigned char *controller_cfg)
{
    PlayerPadBindings *cfg = (PlayerPadBindings *)controller_cfg;
    if (cfg->set == 0) {
        cfg->set = 1;
        cfg->digital = k_gtmain_default_digital_pad_cfg;
        cfg->negcon = k_gtmain_default_analog_pad_cfg;
        cfg->analog = k_gtmain_default_negcon_pad_cfg;
    }
}
