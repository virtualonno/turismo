/* Finds a character's 16x16 cell in the glyph cache, a binary tree keyed on the code's bits;
 * a new code takes the next free cell and gets back the pixels to rasterize there. */
#include "font/kanji_glyph_cache.h"
#include "font/font_decls.h"

unsigned char *glyph_cache_lookup(MenuGlyphCache *cache, unsigned short code, int *u, int *v)
{
    GlyphEntry *entry, *parent, *newEntry;
    unsigned int mask;
    unsigned short side;
    int uBase, y, x, height, vBase;
    int width;
    int nextX, nextY;

    side = 0;
    parent = 0;
    entry = (GlyphEntry *)cache->root;
    mask = 1;
    while (entry != 0) {
        if (code == entry->code) {
            *u = entry->u;
            *v = entry->v;
            return 0;
        }
        parent = entry;
        if ((side = code & mask) == 0)
            entry = entry->left;
        else
            entry = entry->right;
        mask <<= 1;
    }

    uBase = cache->vram.base.uBase;
    nextY = cache->y;
    x = cache->x;
    width = cache->width;
    height = cache->height;
    vBase = cache->vram.base.vBase;
    vBase &= 0xff;
    y = nextY;
    uBase = (uBase & 0x3f) << 2;
    nextX = x + 16;
    if (nextX > width || y + 16 > height) {
        *u = uBase;
        *v = vBase;
        return 0;
    }

    if (nextX >= width) {
        nextX = 0;
        nextY += 16;
    }
    cache->x = nextX;
    cache->y = nextY;
    *u = x + uBase;
    *v = y + vBase;
    newEntry = (GlyphEntry *)cache->next;
    cache->next = newEntry + 1;
    if (parent == 0)
        cache->root = newEntry;
    else if (side == 0)
        parent->left = newEntry;
    else
        parent->right = newEntry;
    newEntry->u = x + uBase;
    newEntry->left = 0;
    newEntry->right = 0;
    newEntry->code = code;
    newEntry->v = y + vBase;
    return cache->pixels + (x >> 1) + (y * cache->stride << 2);
}
