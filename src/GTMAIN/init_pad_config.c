#include "pad_mgr.h"
#include "gtmain_internal.h"

extern struct DigitalControllerBindings k_gtmain_default_digital_pad_cfg;
extern struct NegconControllerBindings k_gtmain_default_analog_pad_cfg;
extern struct AnalogControllerBindings k_gtmain_default_negcon_pad_cfg;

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
