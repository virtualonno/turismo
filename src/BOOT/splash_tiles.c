/* Draws a 640x480 splash picture as six sprites, each on its own texture page. */
#include "boot_internal.h"

static inline unsigned int pack_xy(int x, int y)
{
    return (x & 0xffff) | (y << 16);
}

void draw_splash_tiles(unsigned int *ot, int xy, unsigned int uv, int tpage_base, unsigned int rgb)
{
    int x = (xy << 16) >> 16;
    int tpage = tpage_base | 0x220;

    add_sprt(ot, xy, uv, 0x01000100, rgb);
    add_dr_tpage(ot, tpage);
    xy >>= 16;
    add_sprt(ot, pack_xy(x + 256, xy), uv, 0x01000100, rgb);
    add_dr_tpage(ot, tpage + 1);
    add_sprt(ot, pack_xy(x + 512, xy), uv, 0x01000080, rgb);
    add_dr_tpage(ot, tpage + 2);
    /* Separate local keeps `andi $s1, 0xffff` scheduled before the fourth add_sprt setup. */
    {
        int x0 = x & 0xffff;
        add_sprt(ot, x0 | ((xy + 256) << 16), uv, 0x00e00100, rgb);
    }
    add_dr_tpage(ot, tpage + 16);
    add_sprt(ot, pack_xy(x + 256, xy + 256), uv, 0x00e00100, rgb);
    add_dr_tpage(ot, tpage + 17);
    add_sprt(ot, pack_xy(x + 512, xy + 256), uv, 0x00e00080, rgb);
    add_dr_tpage(ot, tpage + 18);
}

int g_boot_prim_buf_size;
