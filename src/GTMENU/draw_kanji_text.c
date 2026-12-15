/* Draw a JIS kanji string from the kanji VRAM cache in 16- or 12-pixel glyphs, each glyph
 * drawn twice, the second one line lower; Western builds map ASCII (<0x80) to full-width JIS. */
#include "gt_config.h"
#include "kanji_glyph_cache.h"
#include "gtmenu_internal.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

void draw_glyph_16(MenuGlyphCache *cache, unsigned short code, P_TAG *ot, unsigned int xy, unsigned int size);
void draw_glyph_12(MenuGlyphCache *cache, unsigned short code, P_TAG *ot, unsigned int xy, unsigned int size);

void draw_kanji_text(int ot, short x, short y, unsigned int color, int small, unsigned char *text)
{
    MenuGlyphCache *cache;
    short cursor;
    unsigned int code;

    cache = (MenuGlyphCache *)get_kanji_vram_cache();
    cache->color = color;
    if (*text != 0) {
        cursor = x;
        do {
#if GT_LOCALE_WEST
            code = *text;
            if (code < 0x80) {
                code |= 0xa380;
                ++text;
            } else {
                code = text[0] << 8;
                code |= text[1];
                text += 2;
            }
#else
            code = (text[0] << 8) | text[1];
#endif
            if (small == 0) {
                int glyph = code & 0x7f7f;
                draw_glyph_16(cache, jis_to_sjis(glyph) & 0xffff, (void *)ot,
                              (cursor & 0xffff) | (y << 16), 0x100010);
                draw_glyph_16(cache, jis_to_sjis(glyph) & 0xffff, (void *)ot,
                              (cursor & 0xffff) | ((y + 1) << 16), 0x100010);
                cursor += 16;
            } else {
                int glyph = code & 0x7f7f;
                draw_glyph_12(cache, jis_to_sjis(glyph) & 0xffff, (void *)ot,
                              (cursor & 0xffff) | (y << 16), 0xc000c);
                draw_glyph_12(cache, jis_to_sjis(glyph) & 0xffff, (void *)ot,
                              (cursor & 0xffff) | ((y + 1) << 16), 0xc000c);
                cursor += 12;
            }
#if GT_LOCALE_JP
            text += 2;
#endif
        } while (*text != 0);
    }
}
