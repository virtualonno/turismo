#include "font_glyph.h"
#include "tune_setting.h"

/* Packed atlas UV, advance and sprite width/height, indexed by glyph code. */
static struct FontGlyph k_gtmain_tune_font_glyph_metrics[] = {
    { 0x0000,  2, 0x00010002 },
    { 0x0002,  9, 0x000c000a },
    { 0x000c, 10, 0x0012000a },
    { 0x0016, 10, 0x0012000a },
    { 0x0020, 10, 0x0011000a },
    { 0x002a, 10, 0x0011000a },
    { 0x0034, 10, 0x0011000a },
    { 0x003e, 10, 0x0011000a },
    { 0x0048, 10, 0x0011000a },
    { 0x0052,  6, 0x000c0006 },
    { 0x0058, 16, 0x000c0010 },
    { 0x0068, 14, 0x0010000e },
    { 0x0076, 18, 0x00120012 },
    { 0x0088, 12, 0x0012000c },
    { 0x0094, 12, 0x0012000c },
    { 0x00a0, 14, 0x0012000e },
    { 0x00ae, 16, 0x00120010 },
    { 0x00be, 16, 0x00120010 },
    { 0x00ce, 16, 0x00120010 },
    { 0x00de, 14, 0x0012000e },
    { 0x00ec, 16, 0x00110010 },
    { 0x1200, 14, 0x0012000e },
    { 0x120e, 18, 0x00120012 },
    { 0x1220, 16, 0x00120010 },
    { 0x1230, 14, 0x0012000e },
    { 0x123e, 16, 0x00120010 },
    { 0x124e, 14, 0x0013000e },
    { 0x125c, 16, 0x00130010 },
    { 0x126c, 16, 0x00120010 },
    { 0x127c, 18, 0x00110012 },
    { 0x128e, 14, 0x0012000e },
    { 0x129c, 18, 0x00120012 },
    { 0x12ae, 16, 0x00120010 },
    { 0x12be, 16, 0x00120010 },
    { 0x12ce, 16, 0x00120010 },
    { 0x12de, 16, 0x00120010 },
    { 0x12ee, 16, 0x00120010 },
    { 0x2500, 18, 0x00120012 },
    { 0x2512, 14, 0x0011000e },
    { 0x2520, 18, 0x00120012 },
    { 0x2532, 18, 0x00120012 },
    { 0x2544, 16, 0x00120010 },
    { 0x2554, 18, 0x00120012 },
    { 0x2566, 16, 0x00120010 },
    { 0x2576, 18, 0x00120012 },
    { 0x2588, 16, 0x00120010 },
    { 0x2598, 16, 0x00120010 },
    { 0x25a8, 16, 0x00120010 },
    { 0x25b8, 18, 0x00120012 },
    { 0x25ca, 16, 0x00120010 },
    { 0x25da, 15, 0x0012000e },
    { 0x25e8, 16, 0x00120010 },
    { 0x3700, 16, 0x00120010 },
    { 0x3710, 18, 0x00120012 },
    { 0x3722, 12, 0x0012000c },
    { 0x372e, 12, 0x0012000c },
    { 0x373a, 16, 0x00120010 },
    { 0x374a, 16, 0x00110010 },
    { 0x375a, 18, 0x00130012 },
    { 0x376c, 18, 0x00110012 },
    { 0x377e, 18, 0x00110012 },
    { 0x3790, 18, 0x00110012 },
    { 0x37a2, 16, 0x00120010 },
    { 0x37b2, 16, 0x00120010 },
    { 0x37c2, 16, 0x00120010 },
    { 0x37d2, 16, 0x00120010 },
    { 0x37e2, 16, 0x00120010 },
    { 0x4a00, 18, 0x00110012 },
    { 0x4a12, 18, 0x00120012 },
    { 0x4a24, 18, 0x00120012 },
    { 0x4a36, 18, 0x00120012 },
    { 0x4a48, 16, 0x00110010 },
    { 0x4a58, 14, 0x0012000e },
    { 0x4a66, 16, 0x00120010 },
    { 0x4a76, 16, 0x00130010 },
    { 0x4a86, 18, 0x00130012 },
    { 0x4a98, 16, 0x00110010 },
    { 0x4aa8, 14, 0x0012000e },
    { 0x4ab6, 16, 0x00120010 },
    { 0x4ac6, 12, 0x0012000c },
    { 0x4ad2, 18, 0x00120012 },
    { 0x4ae4, 16, 0x00120010 },
    { 0x5d00, 16, 0x00110010 },
    { 0x5d10, 16, 0x00120010 },
    { 0x5d20, 16, 0x00120010 },
    { 0x5d30, 18, 0x00120012 },
    { 0x5d42, 18, 0x00120012 },
    { 0x5d54, 18, 0x00120012 },
    { 0x5d66, 16, 0x00120010 },
    { 0x5d76, 18, 0x00120012 },
    { 0x5d88, 18, 0x00120012 },
    { 0x5d9a, 18, 0x00120012 },
    { 0x5dac, 18, 0x00120012 },
    { 0x5dbe, 18, 0x00120012 },
    { 0x5dd0, 18, 0x00120012 },
    { 0x5de2, 18, 0x00120012 },
    { 0x6f00, 18, 0x00120012 },
    { 0x6f12, 18, 0x00120012 },
    { 0x6f24, 18, 0x00120012 },
    { 0x6f36, 18, 0x00120012 },
    { 0x6f48, 18, 0x00120012 },
    { 0x6f5a, 18, 0x00120012 },
    { 0x6f6c, 18, 0x00120012 },
    { 0x6f7e, 16, 0x00120010 },
    { 0x6f8e, 18, 0x00120012 },
    { 0x6fa0, 18, 0x00120012 },
    { 0x6fb2, 18, 0x00120012 },
    { 0x6fc4, 18, 0x00120012 },
    { 0x6fd6, 16, 0x00120010 },
    { 0x6fe6, 18, 0x00120012 },
    { 0x8100, 18, 0x00120012 },
    { 0x8112, 18, 0x00120012 },
    { 0x8124, 18, 0x00120012 },
    { 0x8136, 18, 0x00120012 },
    { 0x8148, 18, 0x00120012 },
    { 0x815a, 18, 0x00120012 },
    { 0x816c, 18, 0x00120012 },
    { 0x817e, 18, 0x00120012 },
    { 0x8190, 18, 0x00120012 },
    { 0x81a2, 18, 0x00120012 },
    { 0x81b4, 18, 0x00120012 },
    { 0x81c6, 18, 0x00120012 },
    { 0x81d8, 18, 0x00120012 },
    { 0x81ea, 18, 0x00120012 },
    { 0x9300, 18, 0x00120012 },
    { 0x9312, 18, 0x00120012 },
    { 0x9324, 18, 0x00120012 },
    { 0x9336, 18, 0x00120012 },
    { 0x9348, 18, 0x00120012 },
    { 0x935a, 18, 0x00120012 },
    { 0x936c, 18, 0x00120012 },
    { 0x937e, 18, 0x00120012 },
    { 0x9390, 18, 0x00120012 },
    { 0x93a2, 18, 0x00120012 },
    { 0x93b4, 18, 0x00120012 },
    { 0x93c6, 18, 0x00120012 },
    { 0x93d8, 18, 0x00120012 },
    { 0x93ea, 18, 0x00120012 },
    { 0xa500, 18, 0x00130012 },
    { 0xa512, 18, 0x00130012 },
    { 0xa524, 18, 0x00120012 },
    { 0xa536, 18, 0x00120012 },
    { 0xa548, 18, 0x00120012 },
    { 0xa55a, 18, 0x00120012 },
    { 0xa56c, 16, 0x00120010 },
    { 0xa57c, 18, 0x00120012 },
    { 0xa58e, 18, 0x00120012 },
};

#if !defined(VERSION_US) && !defined(VERSION_EU)
/* JP tuning page tiles and the viewport's cursor order. */
#include "tune_diagram_sprites.inc"

extern PitSprite g_gtos_tune_tab_icon_sprs[];
unsigned char tune_page_order[12] = { 0, 1, 0x20, 2, 3, 0x20, 4, 5, 0x20 };
struct TuneViewportCursor tune_viewport_cursor = { 3, 3, 0, 0, tune_page_order, g_gtos_tune_tab_icon_sprs, 0x20, 0 };
asm("\t.globl g_gtmain_setup_selected_category\n"
    "g_gtmain_setup_selected_category = tune_viewport_cursor + 13\n");
#endif

void *add_tpage_prim(unsigned int *ot, unsigned short tpage);
void *add_sprite_prim(unsigned int *ot, unsigned int xy0, unsigned int uv0, unsigned int wh, unsigned int rgb0);

void draw_bitmap_font_text(int ot, int text, int x, int y, unsigned short clut, int shade)
{
    int ch;
    unsigned short clut_val;
    int y_hi;
    struct FontGlyph *glyph_tbl;
    int clut_hi;
    int gray;
    int rgb;
    struct FontGlyph *glyph;
    int adv;

    ch = *(unsigned char *)text;
    text = text + 1;
    shade >>= 1;
    clut_val = clut;
    if (ch != 0) {
        y_hi = y << 0x10;
        glyph_tbl = k_gtmain_tune_font_glyph_metrics;
        clut_hi = clut_val << 0x10;
        gray = shade & 0xff;
        rgb = gray | gray << 8 | gray << 0x10 | 0x1000000;
        do {
            int low = x & 0xffff;
            glyph = (struct FontGlyph *)((ch << 3) + (int)glyph_tbl);
            add_sprite_prim(ot, low | y_hi, glyph->uv | clut_hi, glyph->wh, rgb);
            ch = *(unsigned char *)text;
            adv = glyph->adv;
            ++text;
            x += adv;
        } while (ch != 0);
    }
    add_tpage_prim((unsigned int *)ot, 0x229);
}

int bitmap_font_text_width(unsigned char *text)
{
    int w = 0;
    unsigned char c = *text++;
    if (c != 0) {
        struct FontGlyph *tbl = k_gtmain_tune_font_glyph_metrics;
        do {
            w += tbl[c].adv;
            c = *text++;
        } while (c != 0);
    }
    return w;
}
