/* Loads a page of the game font (gamefont.dat). */
#include "gt_config.h"
#include "../gtmain_internal.h"

#if GT_LOCALE_WEST
void font_load_gamefont(int);

void load_font_page(int page)
{
    font_load_gamefont(page);
}
#endif
