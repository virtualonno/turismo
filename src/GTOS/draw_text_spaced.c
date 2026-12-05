/* Text drawing: each character centred in a cell of fixed pitch. */
#include "gtos_internal.h"

const char char_text[2] = " ";
int font_string_width(int font, char *s);
int font_print_string(int ot, int x, int y, int str);

void draw_text_spaced(int ot, int x, int y, char *text, int pitch, int font)
{
    char *buf = (char *)char_text;
    while (1) {
        char c = *text;
        int w;
        if (c == 0) {
            break;
        }
        *buf = c;
        text++;
        w = font_string_width(font, buf);
        font_print_string(ot, x + ((pitch - w) >> 1), y, (int)buf);
        x += pitch;
    }
}

#include "format_power.inc"

/* Time text: whether a time string is in the hours form ("H-MM'SS"t"). */
int time_has_hours(char *text)
{
    return (unsigned char)text[0] - '0' < 10U & text[1] == '-';
}

/* Time text: draws a time string one character at a time, digits and separators
   at their own advances. */
extern const char char_text[];
static char time_steps[12] = { 8, 8, 4, 8, 8, 4, 8, 8, 8, 0, 0, 0 };
static char time_steps_hours[12] = { 8, 8, 8, 8, 4, 8, 8, 4, 8, 8, 8, 0 };
static char time_offset_steps[12] = { 9, 8, 5, 9, 8, 5, 9, 9, 9, 0, 0, 0 };
static char time_offset_dy[12] = { 0, 0, 255, 0, 0, 255, 0, 0, 0, 0, 0, 0 };
static char time_offset_steps_hours[12] = { 9, 6, 9, 9, 3, 9, 8, 6, 9, 9, 9, 0 };
static char time_offset_dy_hours[12] = { 0, 255, 0, 0, 255, 0, 0, 255, 0, 0, 0, 0 };
int font_print_string(int ot, int x, int y, int str);

void draw_time(int ot, int x, int y, unsigned char *str)
{
    char *offsets = time_steps;
    char *buf = (char *)char_text;
    int i;

    if (time_has_hours(str)) {
        offsets = time_steps_hours;
    }
    for (i = 0; i < 9; i++) {
        char c = (*buf = *str++);
        if (c == 0) {
            break;
        }
        if (c == '1') {
            font_print_string(ot, x + 2, y, buf);
        } else {
            font_print_string(ot, x, y, buf);
        }
        x += offsets[i];
    }
}

static void draw_time_offset(int ot, int x, int y, unsigned char *str)
{
    char *x_offsets = time_offset_steps;
    char *y_offsets = time_offset_dy;
    char *buf = (char *)char_text;
    int i;

    if (time_has_hours(str)) {
        x_offsets = time_offset_steps_hours;
        y_offsets = time_offset_dy_hours;
    }

    for (i = 0; i < 9; i++) {
        if ((*buf = *str++) == 0) {
            break;
        }
        font_print_string(ot, x, y + y_offsets[i], buf);
        x += x_offsets[i];
    }
}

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

#if !defined(VERSION_US) && !defined(VERSION_EU)
#include "font_text_width.inc"
#endif

#include "call_draw_callback.inc"

#include "menu_draw_screen.inc"
