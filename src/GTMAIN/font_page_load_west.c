/* Loads a page of the game font (gamefont.dat). */
#include "gtmain_internal.h"

#ifdef VERSION_WEST
#ifdef VERSION_EU
#define FONT_LOAD_GAMEFONT font_load_gamefont_eu
#else
#define FONT_LOAD_GAMEFONT font_load_gamefont_us
#endif
void FONT_LOAD_GAMEFONT(int);

void load_font_page(int page)
{
    FONT_LOAD_GAMEFONT(page);
}
#endif
