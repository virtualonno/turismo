#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "gt_crt.h"
#include "kanji_glyph_cache.h"
#include "gtmenu_internal.h"
#include "gtmenu_glyph_cache_init.h"
#include "gtmenu_sincos.h"
#include "kanji_vram_cache.h"

extern unsigned char g_gtmenu_glyph_vram_clear_buf[];

void init_kanji_vram_cache(RECT *rect, unsigned int clut_xy)
{
    struct MenuBoundingRect clut_r, tex_r, page_rect;
    KanjiVramCacheBuf *tb;
    KanjiVramCacheBuf *tb_arg;
    unsigned short cx;
    unsigned char *data;
    unsigned short cy;

    crt_memset(g_gtmenu_glyph_vram_clear_buf, 0, (rect->w * rect->h) * 2);
    clut_r.x = clut_xy;
    clut_r.y = (int)clut_xy >> 16;
    clut_r.w = 16;
    clut_r.h = 1;
    page_rect.x = rect->x;
    page_rect.y = rect->y;
    page_rect.w = 64;
    page_rect.h = 256;
    tex_r = page_rect;
    glyph_cache_init(&g_gtmenu_glyph_cache_state.cache);
    tb = &g_gtmenu_glyph_cache_state;
    tb_arg = tb;
    cx = clut_r.x;
    /* kept: pins tb ($a2) and cx ($v0) order ahead of data = tb->data without breaking tb_arg CSE. */
    __asm__("" : "=r"(tb) : "0"(tb), "r"(cx), "r"(cx));
    data = tb->data;
    tb_arg->cache.next = data;
    tb_arg->cache.entry_pool = data;
    /* kept: pins data ($v1) and tb ($a2) across pixels store and preserves cx ($v0) allocation rank. */
    __asm__("" : "=r"(data), "=r"(tb) : "0"(data), "1"(tb), "r"(cx), "r"(cx), "r"(cx));
    tb->cache.pixels = data + 8192;
    cy = clut_r.y;
    tb_arg->cache.tex.half.clut = ((short)cx >> 4) | (cy << 6);
    glyph_cache_set_rect(&tb_arg->cache, (GlyphVramRect *)&tex_r);
    LoadImage((RECT *)&clut_r, (unsigned long *)k_gtmenu_grayscale_clut16);
    DrawSync(0);
}

int get_kanji_vram_cache(void)
{
    return (int)&g_gtmenu_glyph_cache_state;
}
