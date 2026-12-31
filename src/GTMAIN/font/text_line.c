#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "../race_font.h"
#include "font/font_decls.h"
#include "font/font_glyph.h"
#include "../gtmain_domain_decls.h"

struct TextureCache;
struct MenuGlyphCache;
extern struct TextureCache g_gtmain_text_glyph_cache;

void draw_text_line(int ot, int x, int y, unsigned char *str)
{
    unsigned int c;

    font_set_face(RACE_FONT_12);
    font_set_tint(0x808080);
    font_set_ot(ot);
    while ((c = *str) != 0) {
        if ((c & 0x80) == 0) {
            font_set_pos(x, y - 1);
            font_draw_char((char)c);
            x += 12;
            str++;
        } else {
            int y_hi = y << 16;
            int size = 0x000c000c;
            c = (c << 8) | str[1];
            str += 2;
            glyph_cache_draw_kanji(&g_gtmain_text_glyph_cache, jis_to_sjis(c & 0x7f7f), ot, (x & 0xffff) | y_hi, size);
            x += 12;
        }
    }
}
