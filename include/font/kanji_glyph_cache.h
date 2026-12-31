#ifndef KANJI_GLYPH_CACHE_H
#define KANJI_GLYPH_CACHE_H

/* Kanji glyph cache entry (binary search tree node). */
typedef struct GlyphEntry {
    struct GlyphEntry *left;
    struct GlyphEntry *right;
    unsigned short u;
    unsigned short v;
    unsigned short code;
} GlyphEntry;

/* VRAM rectangle descriptor passed to glyph_cache_set_rect. */
typedef struct GlyphVramRect {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
} GlyphVramRect;

/* A cache of kanji glyphs expanded into a VRAM texture, and the colour they are drawn in. */
typedef struct MenuGlyphCache {
    unsigned char *pixels;
    void *entry_pool;
    void *root;
    void *next;
    union {
        struct {
            short x, y, w, h;
        } rect;
        struct {
            short uBase;
            unsigned char vBase;
            unsigned char vBase_hi;
            short area_w;
            short area_h;
        } base;
    } vram;
    union {
        unsigned int word;
        struct {
            unsigned short clut;
            unsigned short tpage;
        } half;
        struct {
            unsigned int clut : 16;
            unsigned int tpage_x : 4;
            unsigned int tpage_y : 1;
            unsigned int hi : 11;
        } bits;
    } tex;
    short x, y, width, height;
    unsigned int color;
    unsigned int palette;   /* CLUT index of set glyph bits in bits 0-3, of clear ones in bits 16-19 */
    short stride;
    unsigned short inset;
} MenuGlyphCache;

/* MenuGlyphCache header followed inline by its 8 KiB glyph-entry pool. */
typedef struct KanjiVramCacheBuf {
    MenuGlyphCache cache;
    GlyphEntry glyph_pool[512];
} KanjiVramCacheBuf;

extern char g_gtmain_shared_kanji_cache[0x830];

void glyph_rasterize_4bpp(unsigned char *dst, const unsigned short *src, int stride);
void draw_kanji_string(unsigned int *ot, int x, int y, unsigned char *str);
int kanji_string_width(unsigned char *text);

#endif
