#ifndef CURSOR_POS_NAV_H
#define CURSOR_POS_NAV_H

#include "../src/GTMENU/gtmenu_internal.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

extern struct MenuBoundingRect circle_to_bounding_rect(int pt, int r);
extern int point_in_rect(RECT *rect, DVECTOR *point);

#endif
