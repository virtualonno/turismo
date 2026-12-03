/* Draw a kanji string from the kanji VRAM cache in 16- or 12-pixel glyphs, each glyph drawn
 * twice, the second one line lower; a byte below 0x80 is the full-width JIS form of that
 * ASCII character. */
#ifdef VERSION_WEST
#ifdef VERSION_EU
#define DRAW_GLYPH_16 draw_glyph_16_eu
#define DRAW_GLYPH_12 draw_glyph_12_eu
#else
#define DRAW_GLYPH_16 draw_glyph_16_us
#define DRAW_GLYPH_12 draw_glyph_12_us
#endif
#include "glyph_cache.h"

unsigned short jis_to_sjis(unsigned short jis);
void DRAW_GLYPH_16();
void DRAW_GLYPH_12();
int get_kanji_vram_cache(void);

void draw_kanji_text_west(int ot, short x, short y, unsigned int color, int small, unsigned char *text)
{
    MenuGlyphCache *cache;
    short cursor;
    unsigned int code;

    cache = (MenuGlyphCache *)get_kanji_vram_cache();
    cache->color = color;
    if (*text != 0) {
        cursor = x;
        do {
            code = *text;
            if (code < 0x80) {
                code |= 0xa380;
                ++text;
            } else {
                code = text[0] << 8;
                code |= text[1];
                text += 2;
            }
            if (small == 0) {
                code &= 0x7f7f;
                DRAW_GLYPH_16(cache, jis_to_sjis(code) & 0xffff, ot,
                             (cursor & 0xffff) | (y << 16), 0x100010);
                DRAW_GLYPH_16(cache, jis_to_sjis(code) & 0xffff, ot,
                             (cursor & 0xffff) | ((y + 1) << 16), 0x100010);
                cursor += 16;
            } else {
                code &= 0x7f7f;
                DRAW_GLYPH_12(cache, jis_to_sjis(code) & 0xffff, ot,
                             (cursor & 0xffff) | (y << 16), 0xc000c);
                DRAW_GLYPH_12(cache, jis_to_sjis(code) & 0xffff, ot,
                             (cursor & 0xffff) | ((y + 1) << 16), 0xc000c);
                cursor += 12;
            }
        } while (*text != 0);
    }
}
#endif
