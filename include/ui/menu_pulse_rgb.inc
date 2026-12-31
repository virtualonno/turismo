#ifdef MENU_PULSE_RGB_STATIC
static
#endif
int MENU_PULSE_RGB_FN(int scale)
{
    unsigned char *rgb = MENU_PULSE_TABLE[(int)MENU_PULSE_PHASE];

    return ((scale * rgb[0] / 255) & 0xff) | (((scale * rgb[1] / 255) & 0xff) << 8) | (((scale * rgb[2] / 255) & 0xff) << 16);
}
