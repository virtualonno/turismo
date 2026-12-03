#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "gtmain_internal.h"

unsigned short jis_to_sjis(unsigned short jis);
void glyph_cache_draw_kanji(struct MenuGlyphCache *cache, unsigned short code, P_TAG *ot, unsigned int xy, unsigned int size);

void draw_kanji_string(int ot, int x, int y, unsigned char *str)
{
    unsigned int c;

    if (kanji_enabled != 1) {
        return;
    }
    while ((c = *str) != 0) {
        c = (c << 8) | str[1];
        str += 2;
        glyph_cache_draw_kanji(
            g_gtmain_kanji_glyph_cache,
            (unsigned short)jis_to_sjis(c & 0x7f7f),
            ot,
            (x & 0xffff) | (y << 16),
            0x000c000c
        );
        x += 12;
    }
}
#if !defined(VERSION_US) && !defined(VERSION_EU)

#endif
