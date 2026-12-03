#include "race_font.h"

#if defined(VERSION_US) || defined(VERSION_EU)
extern short description_panel_rect[4];
#else
short description_panel_rect[4] = { 8, 56, 312, 198 };
#endif
void *draw_rect_poly(unsigned int *, unsigned int *, unsigned int);
void *add_tpage_prim(unsigned int *, unsigned short);

void shade_description_panel(int ot)
{
    draw_rect_poly((unsigned int *)ot, (unsigned int *)description_panel_rect, 0x2000000);
    add_tpage_prim((unsigned int *)ot, 0x200);
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char g_gtmain_jp_license_title_buf[];
#endif
int font_set_face();
int font_set_tint();
int font_print_string(int ot, int x, int y, int text);

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_license_title_buf[];
#endif

void draw_license_title(int ot)
{
    font_set_face(RACE_FONT_24);
    font_set_tint(0x808080);
#if defined(VERSION_US) || defined(VERSION_EU)
    font_print_string(ot, 0x10, 0x11, (int)g_gtmain_license_title_buf);
#else
    font_print_string(ot, 0x10, 0x10, (int)g_gtmain_jp_license_title_buf);
#endif
}
