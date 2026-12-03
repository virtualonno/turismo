#include <sys/types.h>
#include <stdio.h>
#include "gtos_internal.h"
#include "menu_context.h"
#include "texture_cache_def.h"
/* Menu alert colour: the alert pulse table's current RGB entry (white or red) scaled by
   scale/255, as 0x00BBGGRR. */
#include "player_pad.h"

static unsigned char k_gtos_ui_alert_pulse_rgb[16][3] = {
    { 255, 255, 255 }, { 255, 255, 255 }, { 255, 0, 0 }, { 255, 0, 0 },
    { 255, 255, 255 }, { 255, 255, 255 }, { 255, 0, 0 }, { 255, 0, 0 },
    { 255, 255, 255 }, { 255, 255, 255 }, { 255, 0, 0 }, { 255, 0, 0 },
    { 255, 255, 255 }, { 255, 255, 255 }, { 255, 0, 0 }, { 255, 0, 0 },
};

static int menu_pulse_accent_rgb(int scale)
{
    unsigned char *rgb;

    rgb = k_gtos_ui_alert_pulse_rgb[g_gtos_ui_pulse_frame];
    return ((scale * rgb[0] / 255) & 0xff) | (((scale * rgb[1] / 255) & 0xff) << 8) | (((scale * rgb[2] / 255) & 0xff) << 16);
}

/* Menu cursor colour: the pulse table's current RGB entry scaled by scale/255, as 0x00BBGGRR. */

extern unsigned char k_gtos_ui_cursor_pulse_rgb[21][3];

int menu_pulse_color(int scale)
{
    unsigned char *rgb;

    rgb = k_gtos_ui_cursor_pulse_rgb[g_gtos_ui_pulse_frame];
    return ((scale * rgb[0] / 255) & 0xff) | (((scale * rgb[1] / 255) & 0xff) << 8) | (((scale * rgb[2] / 255) & 0xff) << 16);
}

#if defined(VERSION_US) || defined(VERSION_EU)
unsigned char k_gtos_ui_cursor_pulse_rgb[21][3] = {
    { 255, 255, 255 },
    { 245, 245, 245 },
    { 238, 238, 238 },
    { 220, 220, 220 },
    { 212, 212, 212 },
    { 204, 204, 204 },
    { 196, 196, 196 },
    { 188, 188, 188 },
    { 180, 180, 180 },
    { 172, 172, 172 },
    { 154, 154, 154 },
    { 140, 140, 140 },
    { 154, 154, 154 },
    { 180, 180, 180 },
    { 204, 204, 204 },
    { 224, 224, 224 },
    { 2, 2, 3 },
    { 3, 6, 6 },
    { 3, 3, 0 },
    { 4, 0, 4 },
    { 6, 6, 6 },
};
#else
unsigned char k_gtos_ui_cursor_pulse_rgb[21][3] = {
    { 255, 255, 255 },
    { 255, 255, 255 },
    { 238, 238, 238 },
    { 220, 220, 220 },
    { 202, 202, 202 },
    { 184, 184, 184 },
    { 166, 166, 166 },
    { 148, 148, 148 },
    { 130, 130, 130 },
    { 112, 112, 112 },
    { 94, 94, 94 },
    { 70, 70, 70 },
    { 116, 116, 116 },
    { 162, 162, 162 },
    { 192, 192, 192 },
    { 224, 224, 224 },
    { 2, 2, 3 },
    { 3, 6, 6 },
    { 3, 3, 0 },
    { 0, 3, 3 },
    { 6, 6, 6 },
};
#endif
static unsigned char g_gtos_ui_pulse_pad_const = 6;

int menu_pulse_channel(int channel, int scale)
{
    int idx;

    idx = g_gtos_ui_pulse_frame;
    switch (channel) {
    case PULSE_CH_R:
        return scale * k_gtos_ui_cursor_pulse_rgb[idx][0] / 255;
    case PULSE_CH_G:
        return scale * k_gtos_ui_cursor_pulse_rgb[idx][1] / 255;
    case PULSE_CH_B:
    default:
        return scale * k_gtos_ui_cursor_pulse_rgb[idx][2] / 255;
    }
}

void menu_play_sfx(int index);

int menu_step_value(unsigned short buttons, int value, int count, int dec_mask, int inc_mask, int sound, int wrap)
{
    if (buttons & dec_mask) {
        if (sound >= 0) {
            menu_play_sfx(sound);
        }
        value--;
        if (value < 0) {
            if (wrap != 0) {
                value = count - 1;
            } else {
                value = 0;
            }
        }
    }
    if (buttons & inc_mask) {
        if (sound >= 0) {
            menu_play_sfx(sound);
        }
        value++;
        if (value >= count) {
            if (wrap != 0) {
                value = 0;
            } else {
                value = count - 1;
            }
        }
    }
    return value;
}

/* Menu sound: plays a sound effect at half volume, centred. */
void play_sfx_sample(int index, int vol, int pan, int prio);

void menu_play_sfx(int index)
{
    play_sfx_sample(index, 0x4000, 0x40, 0);
}

/* Menu input: reads the pads once a frame into the running menu's two pad states. */

unsigned char *pad_raw_buffer(unsigned int port);
void player_pad_update(PadState *pad, unsigned char *buf);
int gtos_pad_update(void);

int menu_poll_pads(void)
{
    struct MenuContext *menu = g_gtos_active_menu_ctx;

    gtos_pad_update();
    player_pad_update(&menu->pad[0], pad_raw_buffer(0));
    menu->pad_raw[0] = pad_raw_buffer(0);
    player_pad_update(&menu->pad[1], pad_raw_buffer(4));
    menu->pad_raw[1] = pad_raw_buffer(4);
    return 1;
}

/* The menu loop: each frame's update and draw of the screen stack and the slide between
 * screens, and the kanji glyph cache the screens draw text through. */

signed char g_gtos_ui_pulse_frame = 0;
char g_gtos_menu_overlay_active = 0;
static unsigned int k_gtos_ui_blink_pattern_mask = 0x00FFFFFF;
char g_gtos_ui_blink_phase[4] = { 0, 0, 0, 0 };
#if defined(VERSION_US) || defined(VERSION_EU)
short kanji_cache_rect[6] = { 0x180, 0x80, 0x40, 0x80, 0x200, 0 };
#else
short kanji_cache_rect[4] = { 0x180, 0x80, 0x40, 0x80 };
#endif
extern char g_gtmain_shared_kanji_cache[0x830];
asm("\t.extern\tg_gtmain_shared_kanji_cache, 0x830\n");
asm(
    "\t.globl\tblink_on\nblink_on = g_gtos_ui_blink_phase + 1\n"
#if defined(VERSION_US) || defined(VERSION_EU)
    "\t.globl\tblink_on\nblink_on = g_gtos_ui_blink_phase + 1\n"
    "\t.globl\tg_gtos_mc_screen_desc\ng_gtos_mc_screen_desc = kanji_cache_rect + 8\n"
    "\t.globl\tg_gtos_mc_screen_flags_hi\ng_gtos_mc_screen_flags_hi = kanji_cache_rect + 9\n"
#endif
);
#include <libgte.h>
#include <libgpu.h>
#include "kanji_glyph_cache.h"

int invoke_callback(int (*fn)(void));
int menu_pop_screen(void);
void menu_set_fade_speed(int mode);
static void kanji_cache_disable(void);
struct GlyphCache;
struct GlyphCacheVramView;
struct GlyphRect;
struct MenuCtx;
void glyph_cache_reset(struct GlyphCache *cache);
void glyph_cache_set_rect(struct GlyphCacheVramView *cache, struct GlyphRect *rect);
int draw_spaced_text(int ot, int x, int y, int text, int spacing);
int font_text_width_spaced(int font, char *str, int spacing);
unsigned short jis_to_sjis(unsigned short jis);
void glyph_draw(MenuGlyphCache *cache, unsigned short code, P_TAG *ot, unsigned int xy, unsigned int size);

void kanji_cache_init(void);
void menu_draw_screen(struct MenuCtx *ctx, int x_off, int y_off, int mode);

void menu_draw_frame(void)
{
    struct MenuContext *menu;

    menu = g_gtos_active_menu_ctx;
    if (g_gtos_menu_overlay_active != 0) {
        kanji_cache_init();
    }
    switch (menu->slide) {
    case MENU_SCREEN_SLIDE_NONE:
        menu_draw_screen((struct MenuCtx *)g_gtos_active_menu_ctx, 0, 0, 0);
        break;
    case MENU_SCREEN_SLIDE_DOWN: {
        struct MenuContext **ctx_ptr = &g_gtos_active_menu_ctx;
        menu_draw_screen((struct MenuCtx *)*ctx_ptr, 0, -menu->slide_y, 0);
        menu_draw_screen((struct MenuCtx *)*ctx_ptr, 0, menu->height - menu->slide_y, 1);
        break;
    }
    case MENU_SCREEN_SLIDE_UP: {
        struct MenuContext **ctx_ptr = &g_gtos_active_menu_ctx;
        menu_draw_screen((struct MenuCtx *)*ctx_ptr, 0, menu->slide_y - menu->height, 1);
        menu_draw_screen((struct MenuCtx *)*ctx_ptr, 0, menu->slide_y, 0);
        break;
    }
    case MENU_SCREEN_SLIDE_RIGHT: {
        struct MenuContext **ctx_ptr = &g_gtos_active_menu_ctx;
        menu_draw_screen((struct MenuCtx *)*ctx_ptr, -menu->slide_x, 0, 0);
        menu_draw_screen((struct MenuCtx *)*ctx_ptr, menu->width - menu->slide_x, 0, 1);
        break;
    }
    case MENU_SCREEN_SLIDE_LEFT: {
        struct MenuContext **ctx_ptr = &g_gtos_active_menu_ctx;
        menu_draw_screen((struct MenuCtx *)*ctx_ptr, menu->slide_x - menu->width, 0, 1);
        menu_draw_screen((struct MenuCtx *)*ctx_ptr, menu->slide_x, 0, 0);
        break;
    }
    }
}

int menu_is_exiting(void)
{
    struct MenuContext *menu;
    int exiting;

    menu = g_gtos_active_menu_ctx;
    if ((unsigned int)menu->pad == 0) {
        exiting = 0;
    } else {
        exiting = (menu->exiting != 0) << 1;
    }
    return exiting;
}

void menu_slide_start(signed char slide)
{
    struct MenuContext *menu = g_gtos_active_menu_ctx;
    switch (menu->slide) {
    case MENU_SCREEN_SLIDE_NONE:
        menu->slide_x = menu->width;
        break;
    case MENU_SCREEN_SLIDE_RIGHT:
        switch (slide) {
        case MENU_SCREEN_SLIDE_RIGHT:
            menu->slide_x = menu->width;
            break;
        case MENU_SCREEN_SLIDE_LEFT:
            menu->slide_x = 320 - menu->slide_x;
            break;
        }
        break;
    case MENU_SCREEN_SLIDE_LEFT:
        switch (slide) {
        case MENU_SCREEN_SLIDE_RIGHT:
            menu->slide_x = 320 - menu->slide_x;
            break;
        case MENU_SCREEN_SLIDE_LEFT:
            menu->slide_x = menu->width;
            break;
        }
        break;
    }
    if (slide == MENU_SCREEN_SLIDE_DOWN) { menu->slide_y = menu->height; } else if (slide == MENU_SCREEN_SLIDE_UP) { menu->slide_y = menu->height; }
    menu->slide = slide;
}

static void menu_slide_step(void)
{
    struct MenuContext *menu = g_gtos_active_menu_ctx;
    int slide = menu->slide;
    if (slide <= MENU_SCREEN_SLIDE_NONE) {
        return;
    }
    if (slide < MENU_SCREEN_SLIDE_DOWN) {
        menu->slide_x -= menu->step_x;
        if (menu->slide_x < 0) {
            menu->slide = MENU_SCREEN_SLIDE_NONE;
        }
    } else if (slide <= MENU_SCREEN_SLIDE_UP) {
        menu->slide_y -= menu->step_y;
        if (menu->slide_y < 0) {
            menu->slide = MENU_SCREEN_SLIDE_NONE;
        }
    }
}

int menu_update_frame(void)
{
    struct MenuContext *menu;
    signed char *pulse_ptr;
    signed char pulse;
    signed char blink;
    unsigned char cur_slide;
    int input_active;
    int result;
    struct GTScreenDescriptor *screen;
    int action;

    menu = g_gtos_active_menu_ctx;
    kanji_cache_disable();
    menu_set_fade_speed(4);
    pulse_ptr = &g_gtos_ui_pulse_frame;
    pulse = *pulse_ptr;
    *pulse_ptr = pulse + 1;
    if (pulse >= 16) {
        *pulse_ptr = 0;
    }
    blink = g_gtos_ui_blink_phase[0];
    g_gtos_ui_blink_phase[0] = blink + 1;
    if (blink >= 32) {
        g_gtos_ui_blink_phase[0] = 0;
    }
    blink_on = (k_gtos_ui_blink_pattern_mask >> g_gtos_ui_blink_phase[0]) & 1;
    if (menu->slide != MENU_SCREEN_SLIDE_NONE) {
        menu_slide_step();
    }
    if (menu_poll_pads() == 0) {
        result = 0;
        return result;
    }
    cur_slide = (unsigned char)menu->slide;
    if (cur_slide >= MENU_SCREEN_SLIDE_DOWN && cur_slide <= MENU_SCREEN_SLIDE_UP) {
        menu->active[0] = 0;
        menu->active[1] = 0;
        input_active = 0;
    } else {
        input_active = 1;
        menu->active[0] = 1;
        menu->active[1] = 1;
    }
    screen = menu->screens[menu->depth];
    action = invoke_callback(screen->update);
    if (input_active != 0) {
        switch (action) {
        case MENU_ACTION_STAY: {
            int flags = *(char *)&screen->flags;
            unsigned short trig = menu->pad[0].trig;
            result = 1;
            if (flags != 1) {
                return result;
            }
            if ((trig & 8) == 0) {
                result = 1;
                return result;
            }
            menu->exiting = 1;
            break;
        }
        case MENU_ACTION_SLIDE_LEFT:
            menu->leaving = screen;
            menu_slide_start(MENU_SCREEN_SLIDE_LEFT);
            break;
        case MENU_ACTION_SLIDE_RIGHT:
            menu->leaving = screen;
            menu_slide_start(MENU_SCREEN_SLIDE_RIGHT);
            break;
        case MENU_ACTION_ESCAPE:
            menu->exiting = 1;
            printf("menu escape com.\n");
            return 1;
        case MENU_ACTION_POP:
            if (menu_pop_screen() < 0) {
                menu->exiting = 1;
            } else {
                invoke_callback(menu->screens[menu->depth]->resume);
            }
            menu->leaving = screen;
            menu_slide_start(MENU_SCREEN_SLIDE_DOWN);
            break;
        case MENU_ACTION_POP_TWO:
            if (menu_pop_screen() < 0) {
                menu->exiting = 1;
            }
            if (menu_pop_screen() < 0) {
                menu->exiting = 1;
            } else {
                invoke_callback(menu->screens[menu->depth]->resume);
            }
            menu->leaving = screen;
            menu_slide_start(MENU_SCREEN_SLIDE_DOWN);
            break;
        case MENU_ACTION_PUSH:
            menu->leaving = screen;
            invoke_callback(menu->screens[menu->depth]->init);
            menu_slide_start(MENU_SCREEN_SLIDE_UP);
            break;
        }
    }
    return 1;
}

int menu_screen_noop(void)
{
    return 0;
}

void kanji_cache_flush(void)
{
    if (g_gtos_menu_overlay_active) {
        glyph_cache_flush((struct GlyphCache *)g_gtmain_shared_kanji_cache);
    }
}

void kanji_cache_init(void)
{
    struct TextureCache *cache;

    cache = (struct TextureCache *)g_gtmain_shared_kanji_cache;
    glyph_cache_reset((struct GlyphCache *)cache);
    cache->next = cache->pool;
    cache->entries = cache->pool;
    cache->pixels = cache->pool + sizeof(cache->pool);
    cache->clut = 0x114;
    cache->tpage = 0x220;
    glyph_cache_set_rect((struct GlyphCacheVramView *)cache, (struct GlyphRect *)kanji_cache_rect);
    cache->color = 0x02c0c0c0;
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
void draw_kanji_string(void *ot, int x, int y, unsigned char *str)
{
    unsigned int ch;

    if (g_gtos_menu_overlay_active != 1) {
        return;
    }
    while ((ch = *str) != 0) {
        ch = (ch << 8) | str[1];
        str += 2;
        glyph_draw((MenuGlyphCache *)g_gtmain_shared_kanji_cache, jis_to_sjis(ch & 0x7f7f), ot, (x & 0xffff) | (y << 16), 0x000c000c);
        x += 12;
    }
}
#else
void draw_kanji_string(int ot, int x, int y, int text)
{
    if (g_gtos_menu_overlay_active == 1) {
        draw_spaced_text(ot, x, y + 2, text, 0);
    }
}

#endif

static void draw_mixed_sjis_string(void *ot, int x, int y, unsigned char *str)
{
    char text[2];
    unsigned int c;
    int size, row;

    if (g_gtos_menu_overlay_active == 1) {
        text[1] = 0;
        c = *str;
        if (c != 0) {
            row = y << 16;
            size = 0xc000c;
            do {
                /* a Shift-JIS lead byte: 0x80-0x9F or 0xE0-0xFF */
                if ((unsigned char)((c ^ 0xa0) - 0x20) < 0x40) {
                    c = (c << 8) | str[1];
                    glyph_draw((MenuGlyphCache *)g_gtmain_shared_kanji_cache, c, (P_TAG *)ot, (x & 0xffff) | row, size);
                    x += 12;
                    str += 2;
                } else {
                    text[0] = c;
                    draw_spaced_text((int)ot, x, y + 2, (int)text, 0);
                    x += 8;
                    ++str;
                }
                c = *str;
            } while (c != 0);
        }
    }
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
int kanji_string_width(unsigned char *text)
{
    int width;

    width = 0;
    if (*text != 0) {
        do {
            text += 2;
            width += 12;
        } while (*text != 0);
    }
    return width;
}
#else
int kanji_string_width(int text)
{
    return font_text_width_spaced(2, (char *)text, 0);
}

#endif

void kanji_enable(void)
{
    g_gtos_menu_overlay_active = 1;
}

static void kanji_cache_disable(void)
{
    g_gtos_menu_overlay_active = 0;
}
