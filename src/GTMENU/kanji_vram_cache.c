#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "gt_crt.h"
#include "kanji_glyph_cache.h"
#include "gtmenu_internal.h"

extern unsigned char g_gtmenu_glyph_vram_clear_buf[];
extern unsigned short k_gtmenu_grayscale_clut16[16];
void glyph_cache_init(MenuGlyphCache *cache);

void init_kanji_vram_cache(RECT *rect, unsigned int clut_xy)
{
    struct MenuBoundingRect clut_r, tex_r, page_rect;
    /* kept: unpinning lets GCC 2.7.2 alias analysis hoist stack clut_r.y load above cache stores. */
    register KanjiVramCacheBuf *tb __asm__("$6");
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
    cx = clut_r.x;
    tb_arg = tb;
    /* kept: stops GCC 2.7.2 CSE from folding tb_arg back into tb ($a2). */
    __asm__("" : "=r"(tb_arg) : "0"(tb_arg));
    data = tb->data;
    tb->cache.next = data;
    /* kept: pins cx load ahead of entry_pool/pixels stores in GCC 2.7.2 sched2. */
    __asm__("" : "=r"(data) : "0"(data), "r"(cx));
    tb->cache.entry_pool = data;
    tb->cache.pixels = data + 8192;
    cy = clut_r.y;
    /* kept: one-pass block keeps the CLUT halfword store ordered after the cy load. */
    do { tb->cache.tex.half.clut = ((short)cx >> 4) | (cy << 6); } while (0);
    glyph_cache_set_rect(&tb_arg->cache, (GlyphVramRect *)&tex_r);
    LoadImage((RECT *)&clut_r, (unsigned long *)k_gtmenu_grayscale_clut16);
    DrawSync(0);
}

int get_kanji_vram_cache(void)
{
    return (int)&g_gtmenu_glyph_cache_state;
}
