#include "pad_mgr.h"
#include "gtmain_internal.h"



extern struct DigitalControllerBindings k_gtmain_default_digital_pad_cfg;
extern struct NegconControllerBindings k_gtmain_default_analog_pad_cfg;
extern struct AnalogControllerBindings k_gtmain_default_negcon_pad_cfg;

void init_pad_config(unsigned char *controller_cfg)
{
    if (controller_cfg[0] == 0) {
        controller_cfg[0] = 1;
        ((struct DigitalControllerBindings *)&controller_cfg[1])[0] = k_gtmain_default_digital_pad_cfg;
        ((struct NegconControllerBindings *)&controller_cfg[10])[0] = k_gtmain_default_analog_pad_cfg;
        ((struct AnalogControllerBindings *)&controller_cfg[26])[0] = k_gtmain_default_negcon_pad_cfg;
    }
}
