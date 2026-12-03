#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "race_font.h"

struct TextureCache;
struct MenuGlyphCache;
extern struct TextureCache g_gtmain_text_glyph_cache;
int font_draw_char(int ch_arg);
void font_set_pos(int x, int y);
void font_set_ot(int ot);
void font_set_face(int font);
void font_set_tint(unsigned int rgb);
unsigned short jis_to_sjis(unsigned short);
void glyph_cache_draw_kanji(struct MenuGlyphCache *cache, unsigned short code, P_TAG *ot, unsigned int xy, unsigned int size);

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
