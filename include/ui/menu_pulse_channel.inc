int menu_pulse_channel(int channel, int scale)
{
    int idx;

    idx = MENU_PULSE_PHASE;
    switch (channel) {
    case PULSE_CH_R:
        return scale * MENU_PULSE_TABLE[idx][0] / 255;
    case PULSE_CH_G:
        return scale * MENU_PULSE_TABLE[idx][1] / 255;
    case PULSE_CH_B:
    default:
        return scale * MENU_PULSE_TABLE[idx][2] / 255;
    }
}
