/* Tuning screen: the gear-ratio sliders stored into the tuned car's setup, the last slider being the final drive. */
#include "car_setup.h"
#include "tune_setting.h"
#include "gtmain_internal.h"

extern SettingItem g_gtmain_slider_gear_ratios[8];

void setting_save_gear_ratios(void)
{
    int i;
    int gears;

    gears = *(char *)&tune_setting_selection - 1;
    for (i = 0; i < gears; i++) {
        struct CarParts **record = &g_gtmain_tune_car_record_ptr;
        TuneCar *car = (TuneCar *)*record;
        SettingItem *slider = &g_gtmain_slider_gear_ratios[i];
        car->gear_ratio[i] = slider->value;
    }
    ((TuneCar *)g_gtmain_tune_car_record_ptr)->gear_ratio[7] = g_gtmain_slider_gear_ratios[gears].value;
}
