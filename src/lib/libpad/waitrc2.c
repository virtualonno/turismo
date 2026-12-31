#include "hw/psx_hw.h"
#include <sys/types.h>

#ifndef LIBPAD_PRE42
unsigned long _startTime;
unsigned long _waitTime;
#else
static unsigned long _startTime;
static unsigned long _waitTime;
#endif

void setRC2wait(unsigned long wait)
{
    _waitTime = wait;
#ifndef LIBPAD_PRE42
    _startTime = *(volatile unsigned short *)RCNT2_COUNT_ADDR;
#else
    _startTime = *(unsigned short *)RCNT2_COUNT_ADDR;
#endif
}

int chkRC2wait(void)
{
#ifndef LIBPAD_PRE42
    unsigned long now = *(volatile unsigned short *)RCNT2_COUNT_ADDR;

    if (now < _startTime) {
        if (*(volatile unsigned short *)RCNT2_TARGET_ADDR != 0) {
            now += *(volatile unsigned short *)RCNT2_TARGET_ADDR;
        } else {
            now += 0x10000;
        }
    }
    if ((*(volatile unsigned short *)RCNT2_MODE_ADDR) & RCNT_MODE_DIV8_CLOCK) {
        return (now - _startTime) >= _waitTime;
    }
    return ((now - _startTime) >> 3) >= _waitTime;
#else
    unsigned long now;
    unsigned long mode;
    unsigned long prev = -1;

    while (prev != (mode = *(unsigned short *)RCNT2_MODE_ADDR))
        prev = mode;
    now = *(unsigned short *)RCNT2_COUNT_ADDR;
    if (now < _startTime) {
        if (*(unsigned short *)RCNT2_TARGET_ADDR != 0) {
            now += *(unsigned short *)RCNT2_TARGET_ADDR;
        } else {
            now += 0x10000;
        }
    }
    if (mode & RCNT_MODE_DIV8_CLOCK) {
        return (now - _startTime) >= _waitTime;
    }
    return ((now - _startTime) >> 3) >= _waitTime;
#endif
}
