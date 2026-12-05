#include "gtmain_internal.h"
#include "texture_sprite.h"
#include "gt_render.h"
/* Time text: tell the hours form ("1-23'45\"6") from the minutes form. */

int time_has_hours(unsigned char *str)
{
    unsigned char c0;
    int c1;

    c0 = str[0];
    c1 = (char)str[1];
    return (c0 - '0' < 10u) & (c1 == '-');
}

/* Time text: draw a formatted time on an 8-pixel pitch, centring the narrow 1. */

const char glyph_text[4] = " ";
static char narrow_time_char_dx[12] = { 8, 8, 4, 8, 8, 4, 8, 8, 8, 0, 0, 0 };
static char narrow_hours_time_char_dx[12] = { 8, 8, 8, 8, 4, 8, 8, 4, 8, 8, 8, 0 };

void draw_time_narrow(int ot, int x, int y, char *str)
{
    char *width = narrow_time_char_dx;
    char *glyph = (char *)glyph_text;
    char *end;
    int one;

    if (time_has_hours(str)) {
        width = narrow_hours_time_char_dx;
    }
    one = '1';
    end = width + 9;
    do {
        char c = *str++;
        *glyph = c;
        if (!c) {
            break;
        }
        if (c == one) {
            font_print_string(ot, x + 2, y, glyph);
        } else {
            font_print_string(ot, x, y, glyph);
        }
        x += *width++;
    } while ((int)width < (int)end);
}

/* Time text: draw a formatted time glyph by glyph, spacing each position by table. */
extern const char glyph_text[];
static char time_char_dx[12] = { 9, 8, 5, 9, 8, 5, 9, 9, 9, 0, 0, 0 };
static char time_char_dy[12] = { 0, 0, 255, 0, 0, 255, 0, 0, 0, 0, 0, 0 };
static char hours_time_char_dx[12] = { 9, 6, 9, 9, 3, 9, 8, 6, 9, 9, 9, 0 };
#if defined(VERSION_US) || defined(VERSION_EU)
char hours_time_char_dy[12] = { 0, 255, 0, 0, 255, 0, 0, 255, 0, 0, 0, 0 };
#else
char hours_time_char_dy[20] = {
    0x00, 0xff, 0x00, 0x00, 0xff, 0x00, 0x00, 0xff, 0x00, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00,
    0x02, 0x03, 0x00, 0x00,
};
asm("\t.globl g_gtmain_kb_measure_char_buf\n"
    "g_gtmain_kb_measure_char_buf = hours_time_char_dy + 12\n"
    "\t.globl k_gtmain_machine_get_flash_colors\n"
    "k_gtmain_machine_get_flash_colors = hours_time_char_dy + 16\n");
#endif
int font_print_string(int ot, int x, int y, int text);
void draw_time(int ot, int x, int y, unsigned char *str)
{
    char *x_offsets = time_char_dx;
    char *y_offsets = time_char_dy;
    char *buf = (char *)glyph_text;
    int i;

    if (time_has_hours(str)) {
        x_offsets = hours_time_char_dx;
        y_offsets = hours_time_char_dy;
    }

    for (i = 0; i < 9; i++) {
        if ((*buf = *str++) == 0) {
            break;
        }
        font_print_string(ot, x, y + y_offsets[i], buf);
        x += x_offsets[i];
    }
}

/* Sprite drawing: one TextureSprite as an unscaled SPRT with its texture page. */

void *add_tpage_prim(unsigned int *ot, unsigned short tpage);
void *add_sprite_prim(unsigned int *ot, unsigned int xy0, unsigned int uv0, unsigned int wh, unsigned int rgb0);

void draw_sprite(TextureSprite *sprite, unsigned int *ot, int x, int y, int shade_arg)
{
    unsigned char shade = *(unsigned char *)&shade_arg;
    add_sprite_prim(ot, (x & 0xffff) | (y << 16), sprite->uvclut, sprite->wh, shade | (shade << 8) | (shade << 16) | 0x1000000);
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
    unsigned int shade = *(unsigned char *)&shade_in;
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

#if !defined(VERSION_US) && !defined(VERSION_EU)
#include "font_text_width.inc"
#endif

#include "call_draw_callback.inc"

#include "menu_draw_screen.inc"
