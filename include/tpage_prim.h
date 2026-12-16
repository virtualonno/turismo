#ifndef TPAGE_PRIM_H
#define TPAGE_PRIM_H

#include "../src/GTMENU/menu_font.h"

extern void load_packed_tpage_tex(MenuFontPage *font, unsigned int page, void *src);
extern int measure_kerned_string(MenuFont *font, char *str);

#endif
