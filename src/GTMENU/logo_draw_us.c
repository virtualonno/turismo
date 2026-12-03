#ifdef VERSION_US
extern int k_gtmenu_us_logo_icon_col;
extern int k_gtmenu_us_logo_xoff_col;
extern int k_gtmenu_us_alt_logo_icon_col;
extern int k_gtmenu_us_alt_logo_xoff_col;
extern int g_gtmenu_us_logo_index;
extern int g_gtmenu_us_logo_shade_scale;
extern int g_gtmenu_us_logo_alt_flag;
void draw_menu_icon(int, int, int, int);
void *emit_tpage_prim(unsigned int *ot, unsigned short tpage);
void *emit_sprt_prim(unsigned int *ot, unsigned int xy0, unsigned int uv0, unsigned int wh, unsigned int rgb0);

void draw_logo(int ot, int spriteX, int spriteY)
{
    unsigned int packedXY;
    int offset;
    int entryValue;
    int xOffset;
    int otherOffset;
    int scale;
    int packedUV;
    int packedSize;
    int mode;
    int shade;
    short textX;
    short textY;

    packedXY = (unsigned short)spriteX | (unsigned int)(unsigned short)spriteY << 16;
    packedSize = 0x300100;
    packedUV = 0x79a8d000;
    mode = g_gtmenu_us_logo_alt_flag;
    scale = 0x500;
    textX = spriteX;
    textY = spriteY;
    if (mode != 0) {
        offset = g_gtmenu_us_logo_index << 3;
        entryValue = *(short *)((int)&k_gtmenu_us_alt_logo_icon_col + offset);
        xOffset = *(short *)((int)&k_gtmenu_us_alt_logo_xoff_col + offset);
    } else {
        otherOffset = g_gtmenu_us_logo_index << 3;
        entryValue = *(short *)((int)&k_gtmenu_us_logo_icon_col + otherOffset);
        xOffset = *(short *)((int)&k_gtmenu_us_logo_xoff_col + otherOffset);
    }
    shade = scale * g_gtmenu_us_logo_shade_scale / 0x64 & 0xff;
    emit_sprt_prim(ot, packedXY, packedUV, packedSize, shade | shade << 8 | shade << 0x10 | 0x1000000);
    emit_tpage_prim(ot, 0x25f);
    if (g_gtmenu_us_logo_index >= 0) {
        draw_menu_icon(ot, (short)(textX + xOffset), (short)textY, entryValue);
    }
}
#endif

#ifdef VERSION_EU
extern int k_gtmenu_eu_logo_icon_col;
extern int k_gtmenu_eu_logo_xoff_col;
extern int k_gtmenu_eu_alt_logo_icon_col;
extern int k_gtmenu_eu_alt_logo_xoff_col;
extern int g_gtmenu_eu_logo_shade_scale;
void draw_menu_icon(int, int, int, int);
void *emit_tpage_prim(unsigned int *ot, unsigned short tpage);
void *emit_sprt_prim(unsigned int *ot, unsigned int xy0, unsigned int uv0, unsigned int wh, unsigned int rgb0);

extern int g_gtmenu_car_logo_active_idx;
extern int g_gtmenu_eu_logo_alt_flag;

void draw_logo(int ot, int x, int y)
{
    int xy;
    int offset;
    int icon;
    int iconX;
    int wh, uv, shade;
    int alternate;
    short textX, textY;

    xy = x & 0xffff | y << 0x10;
    wh = 0x300100;
    uv = 0x79a8d000;
    alternate = g_gtmenu_eu_logo_alt_flag;
    shade = 0x500;
    textX = x;
    textY = y;
    if (alternate != 0) {
        offset = g_gtmenu_car_logo_active_idx << 3;
        icon = *(short *)((int)&k_gtmenu_eu_alt_logo_icon_col + offset);
        iconX = *(short *)((int)&k_gtmenu_eu_alt_logo_xoff_col + offset);
    } else {
        offset = g_gtmenu_car_logo_active_idx << 3;
        icon = *(short *)((int)&k_gtmenu_eu_logo_icon_col + offset);
        iconX = *(short *)((int)&k_gtmenu_eu_logo_xoff_col + offset);
    }
    shade = shade * g_gtmenu_eu_logo_shade_scale / 0x64 & 0xff;
    emit_sprt_prim(ot, xy, uv, wh, shade | shade << 8 | shade << 0x10 | 0x1000000);
    emit_tpage_prim(ot, 0x25f);
    if (g_gtmenu_car_logo_active_idx >= 0) {
        draw_menu_icon(ot, (short)(textX + iconX), (short)textY, icon);
    }
}
#endif
