#include "gt_config.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "../gtmain_internal.h"
#include "font/font_glyph.h"
#include "../gtmain_domain_decls.h"


void draw_kanji_string(unsigned int *ot, int x, int y, unsigned char *str)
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
            (P_TAG *)ot,
            (x & 0xffff) | (y << 16),
            0x000c000c
        );
        x += 12;
    }
}
#if GT_LOCALE_JP

#endif
