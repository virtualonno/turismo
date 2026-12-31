#ifndef GT_FONT_DECLS_H
#define GT_FONT_DECLS_H

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libapi.h>
#include "font/kanji_glyph_cache.h"
#include "font/font_glyph.h"
#include "input/pad_mgr.h"

struct MenuBounds;

extern void draw_glyph_12(MenuGlyphCache *cache, unsigned short code, P_TAG *ot,
                   unsigned int xy, unsigned int size);
extern void draw_glyph_16(MenuGlyphCache *cache, unsigned short code, P_TAG *ot,
                   unsigned int xy, unsigned int size);
extern void draw_text_centered(int ot, struct MenuBounds *bounds, int y, unsigned int color, char *text);
extern int font_draw_char(int ch_arg);
extern void font_state_draw_string(BitmapFontState *fs, void *ot, int x, int y, char *s);
extern char *format_race_time(char *buf, unsigned int time_ms);
extern unsigned char *glyph_cache_lookup(MenuGlyphCache *cache, unsigned short code, int *u, int *v);
extern void glyph_expand_1bpp_4bpp(unsigned int *dst, const unsigned short *src, unsigned int colors, int stride);
extern void font_draw_mono_string(int ot, int x, int y, char *s);
extern void font_printf(int ot, int x, int y, char *fmt, ...);
extern const char g_gtmain_mode_hdr_arcade[8];
extern const char g_gtmain_mode_hdr_gt[16];
extern const char g_gtmain_mode_s_0[12];
extern const char g_gtmain_mode_s_1[12];
extern const char g_gtmain_mode_s_2[12];
extern const char g_gtmain_mode_s_3[16];
extern const char g_gtmain_mode_s_4[8];
extern struct NegconControllerBindings k_gtmain_default_analog_pad_cfg;
extern struct DigitalControllerBindings k_gtmain_default_digital_pad_cfg;
extern struct AnalogControllerBindings k_gtmain_default_negcon_pad_cfg;
extern void glyph_cache_init(MenuGlyphCache *cache);
extern int gtmenu_strcasecmp(char *str1, char *str2);
extern int blink_pattern;
extern void init_kanji_vram_cache(RECT *rect, unsigned int clut_xy);
extern int menu_font_draw_char(int ch);

#endif
