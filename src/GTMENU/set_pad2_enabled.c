#include "gtmenu_internal.h"

char g_gtmenu_pad1_input_enabled = 0;

void set_pad2_enabled(int flag)
{
    g_gtmenu_pad1_input_enabled = flag != 0;
}

int get_menu_accent_color(void)
{
    int enabled;

    enabled = *(char *)&g_gtmenu_pad1_input_enabled;
    return enabled;
}

/* Whether the pad on a port reports type 1 (the PlayStation mouse) in the high nibble of its second byte. */
extern int g_gtmenu_pad_latched_type_byte;

int pad_is_mouse(int port)
{
    return (unsigned char)((*(unsigned char *)((int)&g_gtmenu_pad_latched_type_byte + ((unsigned int)port >> 2) * 64) & 0xf0 ^ 0x10) == 0);
}

/* Holds pad events back for the first frames after a page loads. */

int pad_delay = 0;

void delay_pad_input(void)
{
    pad_delay = 4;
}
