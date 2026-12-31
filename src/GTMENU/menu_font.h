/* Menu bitmap fonts: glyph metrics and the state of a loaded font page. */
#ifndef MENU_FONT_H
#define MENU_FONT_H

/* One entry of a font's glyph table, indexed by character code. */
typedef struct {
    unsigned short uv;
    unsigned char w, h;         /* sprite size; h 0: no glyph */
    unsigned char dx, dy;       /* sprite offset from the pen */
    unsigned char advance;
    unsigned char tail_align;
} MenuFontGlyph;

/* A glyph read as two words: h << 24 | w << 16 | uv, advance << 16 | dy << 8 | dx. */
typedef struct {
    unsigned int uvSize;
    unsigned int offset;
} MenuFontGlyphWords;

/*
 * Font state.  kerns[c] holds 32 words of 4-bit steps, one per following
 * character c2 at word c2 >> 3, bits (c2 & 7) * 4.
 */
typedef struct MenuFont {
    MenuFontGlyph *glyphs;
    unsigned int **kerns;
    unsigned short base_clut;
    unsigned short tpage;
    unsigned int color;         /* sprite r, g, b and GPU code */
    short x, y;                 /* pen */
    void *ot;                   /* OT entry, then the last glyph linked after it */
    unsigned short clut;
    short id;                   /* selected font 0..3 */
    short cursor;
    short pitch;
} MenuFont;

/* The head of a MenuFont with its tpage spelt as GPU bit-fields. */
typedef struct {
    void *glyphs;
    unsigned int **kerns;
    unsigned short base_clut;
    unsigned int tp_id : 5;
    unsigned int abr : 2;
    unsigned int tp : 2;
    unsigned int pad_tp : 7;
    unsigned char r, g, b, code;
    int pen_and_render_state[4];
} MenuFontPage;

void font_add_tpage(MenuFont *font, unsigned int *ot);

extern MenuFontGlyph k_gtmenu_font0_glyphs[];
extern MenuFontGlyph k_gtmenu_font2_glyphs[];
extern MenuFontGlyph k_gtmenu_font3_glyphs[];
extern MenuFontGlyph k_gtmenu_us_font0_glyphs[], k_gtmenu_us_font1_glyphs[], k_gtmenu_us_font3_glyphs[];
extern MenuFontGlyph menuFont24Data[];
extern unsigned int *k_gtmenu_font0_kern_rows[];
extern unsigned int *k_gtmenu_font1_kern_rows[];
extern unsigned int *k_gtmenu_font3_kern_rows[];

extern void menu_font_draw_text(int ot, int x, int y, char *str_in);
extern int menu_font_measure_text(int unused_mode, char *text);
extern MenuFont g_gtmenu_kanji_font_state;

#endif
