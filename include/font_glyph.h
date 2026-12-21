#ifndef FONT_GLYPH_H
#define FONT_GLYPH_H

#include "gt_config.h"

/* One glyph of a font table: atlas uv (u | v << 8), advance, and wh as (h << 16) | w. */
struct FontGlyph {
    unsigned short uv;
    short adv;
    unsigned int wh;
};

/* Byte-addressed glyph metrics entry used for proportional string width measurement. */
typedef struct {
    unsigned char metrics_prefix[6];
    unsigned char adv;
    unsigned char pad_2[1];
} GlyphInfo;

/* Word-packed view of PlayStation SDK SPRT (20 bytes, 4-byte aligned). */
typedef struct {
    unsigned int tag;
    unsigned int color;
    short x, y;
    unsigned short uv, tpage;
    unsigned short w, h;
} GlyphPacket;

/* Word-packed glyph metrics: w0 = u0|v0|width|height, w1 = x_bearing|y_bearing|advance. */
typedef struct {
    unsigned int w0;
    unsigned int w1;
} GlyphPair;

/* Shared bitmap-font renderer state. */
typedef struct BitmapFontState {
    GlyphPair *glyphs;
    unsigned int **kerns;
    unsigned short base_clut;
    unsigned short base_tpage;
    unsigned int color;
    int origin_xy;
    void *ot;
    unsigned short clut;
    short font_id;
    short cursor_x;
    short pitch;
} BitmapFontState;

extern BitmapFontState g_gtos_font_state;
extern BitmapFontState g_gtmain_font_state;
extern GlyphInfo font0_glyphs[];
extern GlyphInfo font1_glyphs[];
extern GlyphInfo font2_glyphs[];
extern GlyphInfo font3_glyphs[];
extern int g_gtmain_eu_font_glyph_spacing;
extern int g_gtmain_us_font_glyph_spacing;
extern int g_gtos_eu_font_glyph_spacing;
extern int g_gtos_us_font_glyph_spacing;

void font_set_face(int font);
void font_set_mode(int mode);
void font_set_tint(unsigned int rgb);
int font_string_width(int font, char *s);
void font_print_string(void *ot, int x, int y, const char *text);

/* Bitfield-packed font atlas header initialized when uploading a 64x256 sheet. */
typedef struct BitmapFontAtlas {
    unsigned char pad_0[8];
    unsigned short clut;
    unsigned int tp_id : 5;
    unsigned int abr : 2;
    unsigned int tp : 2;
    unsigned int pad_tp : 7;
    unsigned char r, g, b, code;
    unsigned char pad_1[16];
} BitmapFontAtlas;

/* Menu font IDs passed to menu_font_select(). */
typedef enum MenuFontId {
    MENU_FONT_16 = 0,
    MENU_FONT_24 = 1,
    MENU_FONT_20 = 2,
    MENU_FONT_20_ALT = 3
} MenuFontId;

#if GT_LOCALE_WEST
#define FONT_GLYPH_FETCH(glyph, ch, x, y, uv_size, metrics, height, w0_fld, w1_fld) \
    glyph += (ch); \
    (y) >>= 16; \
    (uv_size) = (glyph)->w0_fld; \
    (metrics) = (glyph)->w1_fld; \
    (height) = (uv_size) >> 24; \
    (x) >>= 16
#define FONT_GLYPH_Y_PRE(py, y, metrics) int py = (y) + (((metrics) >> 8) & 0xff) - 4
#define FONT_GLYPH_Y_VAL(py, y, metrics) (py)
#define FONT_KERN_WORD_INDEX(ch) (((unsigned char)(ch)) >> 3)
#define FONT_SPACED_KERN_STEP(text, next, idx, shift, adj, kern, code) \
    (text)++; \
    (next) = *(text); \
    (idx) = ((unsigned char)(next)) >> 3; \
    (shift) = ((next) & 7) << 2; \
    (adj) = ((kern)[code][idx] >> (shift)) & 0xf
#else
#define FONT_GLYPH_FETCH(glyph, ch, x, y, uv_size, metrics, height, w0_fld, w1_fld) \
    (x) >>= 16; \
    glyph += (ch); \
    (uv_size) = (glyph)->w0_fld; \
    (metrics) = (glyph)->w1_fld; \
    (height) = (uv_size) >> 24
#define FONT_GLYPH_Y_PRE(py, y, metrics) int py
#define FONT_GLYPH_Y_VAL(py, y, metrics) ((y) + (((metrics) >> 8) & 0xff))
#define FONT_KERN_WORD_INDEX(ch) ((ch) >> 3)
#define FONT_SPACED_KERN_STEP(text, next, idx, shift, adj, kern, code) \
    (next) = *(signed char *)++(text); \
    (idx) = (next) >> 3; \
    (shift) = ((next) & 7) << 2; \
    (adj) = ((kern)[code][idx] >> (shift)) & 0xf
#endif

#endif
