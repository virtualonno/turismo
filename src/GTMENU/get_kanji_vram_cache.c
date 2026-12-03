#include "gtmenu_internal.h"

int get_kanji_vram_cache(void)
{
    return (int)g_gtmenu_glyph_cache_state;
}
