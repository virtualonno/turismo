enum {
    MF_ADV_US_FONT_16 = 0,
    MF_ADV_US_FONT_24 = 1,
    MF_ADV_US_FONT_18_A = 2,
    MF_ADV_US_FONT_18_B = 3
};

#ifdef VERSION_US
/* Advance of a menu-font character less its kerning step before the next one. */
#include "menu_font.h"

extern MenuFontGlyph k_gtmenu_us_font0_glyphs[], k_gtmenu_us_font1_glyphs[], k_gtmenu_us_font3_glyphs[];
extern unsigned int *k_gtmenu_us_font0_kern_rows[], *k_gtmenu_us_font1_kern_rows[], *k_gtmenu_us_font3_kern_rows[];

int menu_font_kern_advance_us(int font, const signed char *pair)
{
    const MenuFontGlyph *glyphs;
    unsigned int **kerning;
    int c;
    unsigned int next;
    unsigned int word, column, shift;

    switch (font) {
    case MF_ADV_US_FONT_24:
        glyphs = k_gtmenu_us_font1_glyphs;
        kerning = k_gtmenu_us_font1_kern_rows;
        break;
    case MF_ADV_US_FONT_16:
        glyphs = k_gtmenu_us_font0_glyphs;
        kerning = k_gtmenu_us_font0_kern_rows;
        break;
    case MF_ADV_US_FONT_18_A:
        glyphs = k_gtmenu_us_font3_glyphs;
        kerning = k_gtmenu_us_font3_kern_rows;
        break;
    case MF_ADV_US_FONT_18_B:
        glyphs = k_gtmenu_us_font3_glyphs;
        kerning = k_gtmenu_us_font3_kern_rows;
        break;
    default:
        return 0;
    }

    next = pair[1];
    c = pair[0];
    column = (next >> 3) & 31;
    shift = (next & 7) * 4;
    word = kerning[c][column] >> shift;
    return glyphs[c].advance - (word & 15);
}
#endif

#ifdef VERSION_EU
/* Advance of a menu-font character less its kerning step before the next one. */
#include "menu_font.h"

int menu_font_kern_advance_eu(int font, const signed char *pair)
{
    const MenuFontGlyph *glyphs;
    unsigned int **kerning;
    int c;
    unsigned int next;
    unsigned int word, column, shift;

    switch (font) {
    case MF_ADV_US_FONT_24:
        glyphs = menuFont24Data;
        kerning = k_gtmenu_font1_kern_rows;
        break;
    case MF_ADV_US_FONT_16:
        glyphs = k_gtmenu_font0_glyphs;
        kerning = k_gtmenu_font0_kern_rows;
        break;
    case MF_ADV_US_FONT_18_A:
        glyphs = k_gtmenu_font3_glyphs;
        kerning = k_gtmenu_font3_kern_rows;
        break;
    case MF_ADV_US_FONT_18_B:
        glyphs = k_gtmenu_font3_glyphs;
        kerning = k_gtmenu_font3_kern_rows;
        break;
    default:
        return 0;
    }

    next = pair[1];
    c = pair[0];
    column = (next >> 3) & 31;
    shift = (next & 7) * 4;
    word = kerning[c][column] >> shift;
    return glyphs[c].advance - (word & 15);
}
#endif
