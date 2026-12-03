/* Draw a JIS kanji string from the kanji VRAM cache in 16- or 12-pixel glyphs, each glyph
 * drawn twice, the second one line lower. */
#include "glyph_cache.h"
#include "gtmenu_internal.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

void draw_glyph_16_jp(MenuGlyphCache *cache, unsigned short code, P_TAG *ot, unsigned int xy, unsigned int size);
void draw_glyph_12_jp(MenuGlyphCache *cache, unsigned short code, P_TAG *ot, unsigned int xy, unsigned int size);

int draw_kanji_text(int ot, short x, short y, unsigned int color, int small, unsigned char *text)
{
    MenuGlyphCache *cache;
    short cursor;
    int c;

    cache = (MenuGlyphCache *)get_kanji_vram_cache();
    cache->color = color;
    if ((c = *text) != 0) {
        cursor = x;
        do {
            int code = (text[0] << 8) | text[1];
            if (small == 0) {
                int glyph = code & 0x7f7f;
                draw_glyph_16_jp(cache, jis_to_sjis(glyph) & 0xffff, (void *)ot,
                              (cursor & 0xffff) | (y << 16), 0x100010);
                draw_glyph_16_jp(cache, jis_to_sjis(glyph) & 0xffff, (void *)ot,
                              (cursor & 0xffff) | ((y + 1) << 16), 0x100010);
                cursor += 16;
            } else {
                int glyph = code & 0x7f7f;
                draw_glyph_12_jp(cache, jis_to_sjis(glyph) & 0xffff, (void *)ot,
                              (cursor & 0xffff) | (y << 16), 0xc000c);
                draw_glyph_12_jp(cache, jis_to_sjis(glyph) & 0xffff, (void *)ot,
                              (cursor & 0xffff) | ((y + 1) << 16), 0xc000c);
                cursor += 12;
            }
            text += 2;
        } while ((c = *text) != 0);
    }
    return c;
}
