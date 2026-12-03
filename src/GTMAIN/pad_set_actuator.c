#include "gtmain_internal.h"

void pad_set_actuator(int port, char small_motor, char large_motor)
{
    char *base = g_gtmain_pad_driver_state;
    char *p = (port << 3) + base;
    p[0x13] = small_motor;
    p[0x14] = large_motor;
    p[0x12] = 1;
}
