#include "gt_config.h"
#include "menu_font.h"

enum {
    MF_ADV_US_FONT_16 = 0,
    MF_ADV_US_FONT_24 = 1,
    MF_ADV_US_FONT_18_A = 2,
    MF_ADV_US_FONT_18_B = 3
};

#if GT_LOCALE_WEST
/* Advance of a menu-font character less its kerning step before the next one. */
#if GT_LOCALE_US
extern MenuFontGlyph k_gtmenu_us_font0_glyphs[], k_gtmenu_us_font1_glyphs[], k_gtmenu_us_font3_glyphs[];
extern unsigned int *k_gtmenu_us_font0_kern_rows[], *k_gtmenu_us_font1_kern_rows[], *k_gtmenu_us_font3_kern_rows[];
#define MF_FONT0_GLYPHS k_gtmenu_us_font0_glyphs
#define MF_FONT1_GLYPHS k_gtmenu_us_font1_glyphs
#define MF_FONT3_GLYPHS k_gtmenu_us_font3_glyphs
#define MF_FONT0_KERNS  k_gtmenu_us_font0_kern_rows
#define MF_FONT1_KERNS  k_gtmenu_us_font1_kern_rows
#define MF_FONT3_KERNS  k_gtmenu_us_font3_kern_rows
#else
#define MF_FONT0_GLYPHS k_gtmenu_font0_glyphs
#define MF_FONT1_GLYPHS menuFont24Data
#define MF_FONT3_GLYPHS k_gtmenu_font3_glyphs
#define MF_FONT0_KERNS  k_gtmenu_font0_kern_rows
#define MF_FONT1_KERNS  k_gtmenu_font1_kern_rows
#define MF_FONT3_KERNS  k_gtmenu_font3_kern_rows
#endif

int menu_font_kern_advance_west(int font, const signed char *pair)
{
    const MenuFontGlyph *glyphs;
    unsigned int **kerning;
    int c;
    unsigned int next;
    unsigned int word, column, shift;

    switch (font) {
    case MF_ADV_US_FONT_24:
        glyphs = MF_FONT1_GLYPHS;
        kerning = MF_FONT1_KERNS;
        break;
    case MF_ADV_US_FONT_16:
        glyphs = MF_FONT0_GLYPHS;
        kerning = MF_FONT0_KERNS;
        break;
    case MF_ADV_US_FONT_18_A:
        glyphs = MF_FONT3_GLYPHS;
        kerning = MF_FONT3_KERNS;
        break;
    case MF_ADV_US_FONT_18_B:
        glyphs = MF_FONT3_GLYPHS;
        kerning = MF_FONT3_KERNS;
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
