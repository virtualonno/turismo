#include "gt_crt.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "glyph_cache.h"

typedef struct {
    short x, y, w, h;
} __attribute__((aligned(4))) KanjiVramRect;

typedef struct {
    void *end;
    void *cur;
    int before_start_padding;
    void *start;
    int vram_origin_reserved;
    int vram_extent_reserved;
    unsigned short clut;
    unsigned short pad1A;
    unsigned char pad1C[20];
    unsigned char data[8192];
} KanjiVramCacheBuf;

extern unsigned char g_gtmenu_glyph_vram_clear_buf[];
extern KanjiVramCacheBuf g_gtmenu_glyph_cache_state;
extern unsigned short k_gtmenu_grayscale_clut16[];
void glyph_cache_init(MenuGlyphCache *cache);
struct GlyphCacheArea;
struct VramArea;
void glyph_cache_set_rect(struct GlyphCacheArea *cache, struct VramArea *area);

void init_kanji_vram_cache(KanjiVramRect *rect, unsigned int clut_xy)
{
    KanjiVramRect clut_r;
    KanjiVramRect tex_r;
    KanjiVramRect page_rect;
    register KanjiVramCacheBuf *tb __asm__("$6");
    KanjiVramCacheBuf *tb_arg;
    register unsigned short cx __asm__("$2");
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
    glyph_cache_init(&g_gtmenu_glyph_cache_state);
    tb = &g_gtmenu_glyph_cache_state;
    tb_arg = tb;
    cx = clut_r.x;
    __asm__("" : "=r"(tb_arg), "=r"(cx) : "0"(tb_arg), "1"(cx));
    data = tb->data;
    __asm__("" : "=r"(data) : "0"(data));
    g_gtmenu_glyph_cache_state.start = data;
    g_gtmenu_glyph_cache_state.cur = data;
    tb->end = data + 8192;
    cy = clut_r.y;
    __asm__("" : "=r"(cy) : "0"(cy) : "memory");
    g_gtmenu_glyph_cache_state.clut = ((short)cx >> 4) | (cy << 6);
    glyph_cache_set_rect(tb_arg, &tex_r);
    LoadImage(&clut_r, k_gtmenu_grayscale_clut16);
    DrawSync(0);
}
