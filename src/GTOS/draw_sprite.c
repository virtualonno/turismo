#include "texture_sprite.h"
#include "gt_render.h"
#include "gtos_internal.h"
/* Sprite drawing: one TextureSprite as an unscaled SPRT with its texture page. */

void *add_tpage_prim(unsigned int *ot, unsigned short mode);

void draw_sprite(TextureSprite *sprite, unsigned int *ot, int x, int y, int shade)
{
    unsigned char s = shade;
    add_sprite_prim(ot, (x & 0xffff) | (y << 16), sprite->uvclut, sprite->wh, s | (s << 8) | (s << 16) | 0x1000000);
    add_tpage_prim(ot, (unsigned short)sprite->tpage | 0x220);
}

/* Sprite drawing: one TextureSprite scaled by scale/128 as a POLY_FT4. */

void draw_sprite_scaled(TextureSprite *sprite, char *ot, int x, int y, int shade_in, int scale)
{
    int w = (scale * sprite->w) >> 7;
    unsigned int uv = sprite->uvclut;
    int h = (scale * sprite->h) >> 7;
    struct PolyFT4 **pp = &g_gpu_pkt_ptr;
    struct PolyFT4 *p = *pp;
    unsigned int shade = (unsigned char)shade_in;
    unsigned int u0, tv0;
    unsigned int ot_next;
    unsigned int p8;

    p->tag = 0x09000000;
    p->code = shade | (shade << 8) | (shade << 16) | 0x2c000000;
    p->x0 = x;
    p->y0 = y;
    p->y1 = y;
    p->x2 = x;
    p->uv0 = uv;
    x += w;
    p->x1 = x;
    p->x3 = x;
    u0 = uv & 0xff;
    tv0 = (uv >> 8) & 0xff;
    y += h;
    p->y2 = y;
    p->y3 = y;
    p->uv1 = ((u0 + sprite->w - 1) & 0xff) | (tv0 << 8) | (sprite->tpage << 16);
    p->uv2 = u0 | (((tv0 + sprite->h - 1) & 0xff) << 8);
    p->uv3 = ((u0 + sprite->w - 1) & 0xff) | (((tv0 + sprite->h - 1) & 0xff) << 8);
    p8 = (unsigned int)p << 8;
    LWL_OFF(ot_next, ot + 2, 0);
    SWL_OFF(p8, ot, 2);
    SWL_OFF(ot_next, p, 2);
    *pp = p + 1;
}
