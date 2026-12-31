#ifndef CHOICE_RECT_H
#define CHOICE_RECT_H

#include "graphics/screen_rect.h"

static __inline__ void set_rect(ScreenRect *dst, short x0, short y0, short x1, short y1)
{
    ScreenRect rect;
    rect.x0 = x0;
    rect.y0 = y0;
    rect.x1 = x1;
    rect.y1 = y1;
    *dst = rect;
}

#endif
