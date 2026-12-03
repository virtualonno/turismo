#include <sys/types.h>
#include <libgte.h>
#include <libapi.h>
#include <libgpu.h>
#include "gt_crt.h"
#include "heap.h"
#include "kanji_glyph_cache.h"
#include "link_area.h"
#include "page_node.h"
#include "gtmenu_internal.h"

int rect_contains_point(RECT r, short px, short py)
{
    if (px >= r.x && px < r.x + r.w && py >= r.y && py < r.y + r.h) {
        return 1;
    }
    return 0;
}

/* origin: x in the low half, y in the high half; the coordinates are relative to it */
enum {
    LINK_HIT_AREA_POLY = 3
};

int link_area_hit(struct LinkArea *area, int origin, int x, int y)
{
    unsigned int shape;
    int hit;
    int left;
    int top;
    int py;
    int dx;
    int dy;
    unsigned short radius;

    shape = area->shape;
    hit = 0;
    switch (shape) {
    case AREA_RECT:
        left = origin & 0xffff;
        x = (short)x;
        if (x >= left + area->coords.u[0] && x < left + area->coords.u[2]) {
            py = (short)y;
            top = (unsigned int)origin >> 16;
            if (py >= top + area->coords.u[1] && py < top + area->coords.u[3]) {
                goto hit;
            }
        }
        break;
    case AREA_CIRCLE:
        dx = (x - (origin + area->coords.u[2])) << 16 >> 16;
        dy = (int)((y - (((unsigned int)origin >> 16) + area->coords.u[3])) << 16) >> 16;
        radius = area->coords.u[0];
        if (radius * radius >= dx * dx + dy * dy) {
        hit:
            hit = 1;
        }
        break;
    case LINK_HIT_AREA_POLY: default:
        break;
    }
    return hit;
}

typedef struct {
    unsigned int flags;
    unsigned char before_glyph_shift_padding[76];
    int glyphOffset;
} MenuGlyphState;

extern unsigned char *glyph_cache_lookup(MenuGlyphCache *cache, unsigned short code, int *u, int *v);
extern void glyph_expand_1bpp_4bpp(unsigned int *dst, const unsigned short *src, unsigned int colors, int stride);

void draw_cached_glyph(unsigned short code, P_TAG *ot, unsigned int xy, unsigned int size, int mode)
{
    int u, v;
    int offset = 0;
    MenuGlyphCache *cache;
    unsigned char *bitmap;
    MenuGlyphState *state;
    unsigned int texture, uv, vpage;
    int command;
    unsigned int color;
    int x, y, w, h, right, bottom, w1, vCoord;
    POLY_FT4 *p;

    cache = (MenuGlyphCache *)get_kanji_vram_cache();
    bitmap = glyph_cache_lookup(cache, code, &u, &v);
    if (bitmap != 0)
        glyph_expand_1bpp_4bpp(bitmap, (const unsigned short *)Krom2RawAdd2(code), cache->palette, cache->stride);

    state = (MenuGlyphState *)&g_gtmenu_page_parse_flags;
    __asm__("" : "=r"(state) : "0"(state));
    if (state->flags & 0x20000)
        offset = state->glyphOffset;

    texture = cache->tex.word;
    if (mode == 1) {
        command = 0x2e;
        texture &= ~0x600000;
    } else {
        command = 0x2c;
    }

    x = xy << 16;
    x >>= 16;
    w = size << 16;
    w >>= 16;
    h = size >> 16;
    h -= 1;
    color = command << 24;
    y = xy >> 16;
    color |= cache->color;
    w1 = w - 1;
    vCoord = v;
    color &= 0xff000000;
    color |= g_gtmenu_page_cur_text_color;
    uv = (vCoord & 255) << 8;
    vpage = vCoord & 0x100;
    uv |= u & 255;
    texture += (u & 0x1f00) << 8;
    texture += vpage << 12;

    p = (POLY_FT4 *)g_gpu_pkt_ptr;
    g_gpu_pkt_ptr = (unsigned int *)(p + 1);
    {
        unsigned int ot_next;
        unsigned int _sh = (unsigned int)p << 8;
        __asm__ volatile ("lwl %0, 2(%1)" : "=r"(ot_next) : "r"(ot));
        __asm__ volatile ("swl %0, 2(%1)" : : "r"(_sh), "r"(ot) : "memory");
        __asm__ volatile ("swl %0, 2(%1)" : : "r"(ot_next), "r"(p) : "memory");
    }
    setlen(p, 9);
    *(unsigned int *)&p->r0 = color;
    p->tpage = (int)texture >> 16;
    p->clut = texture;
    right = x + w1;
    bottom = y + h;
    p->x0 = x + offset;
    p->y0 = y;
    p->x1 = right + offset;
    p->y1 = y;
    p->x2 = x;
    p->y2 = bottom;
    p->x3 = right;
    p->y3 = bottom;
    *(unsigned short *)&p->u0 = uv;
    *(unsigned short *)&p->u1 = uv + 15;
    *(unsigned short *)&p->u2 = uv + 0xf00;
    *(unsigned short *)&p->u3 = uv + 0xf0f;
}

int alloc_page_link_rect(void)
{
    int rect;

    rect = heap_alloc(0x30);
    crt_memset(rect, 0, 0x30);
    return rect;
}
