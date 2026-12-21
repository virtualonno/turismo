#ifndef MENU_PULSE_H
#define MENU_PULSE_H

/* RGB channel selectors passed to menu_pulse_channel(). */
typedef enum MenuPulseChannel {
    PULSE_CH_R = 0,
    PULSE_CH_G = 1,
    PULSE_CH_B = 2
} MenuPulseChannel;

int menu_gray_color(int level);

#endif
