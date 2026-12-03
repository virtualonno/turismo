#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "gtmenu_internal.h"

typedef struct {
    unsigned short x;
    unsigned short y;
    unsigned short u;
    unsigned short v;
} KanjiVramCacheConfig;

extern KanjiVramCacheConfig g_gtmenu_glyph_cache_vram_cfg;

void init_kanji_vram_cache(RECT *rect, unsigned int clut_xy);

void upload_kanji_vram(void)
{
    RECT r;
    int pad[2];
    unsigned int uv;
    uv = g_gtmenu_glyph_cache_vram_cfg.u | (g_gtmenu_glyph_cache_vram_cfg.v << 16);
    r.w = 64;
    r.h = 256;
    r.x = g_gtmenu_glyph_cache_vram_cfg.x;
    r.y = g_gtmenu_glyph_cache_vram_cfg.y;
    init_kanji_vram_cache(&r, uv);
}
