#ifndef PAUSE_MENU_H
#define PAUSE_MENU_H

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

enum { PAUSE_ITEM_GHOST = 7 };

extern RECT g_gtmain_eu_pause_menu_box;

void init_pause_menu(void);
void draw_pause_menu(void);

#endif
