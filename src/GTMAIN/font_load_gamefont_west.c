#include "gt_config.h"
#include "race_font.h"
#include "font_glyph.h"

#if GT_LOCALE_WEST
extern signed char g_gtmain_gamefont_loaded_page;

void *cd_load_file_retry(char *path, void *buf, unsigned int size, unsigned int out_len);
void font_upload_sheet(BitmapFontAtlas *info, unsigned int page, void *src);
void font_set_face(int);
void font_set_mode(int);
void font_set_tint(unsigned int);

void font_load_gamefont(int page)
{
    char buffer[0x8000];
    int data;

    if (g_gtmain_gamefont_loaded_page != page) {
        data = (int)cd_load_file_retry("gamefont.dat", buffer, sizeof(buffer), 0);
        g_gtmain_gamefont_loaded_page = page;
        font_upload_sheet(&g_gtmain_font_state, (unsigned int)(signed char)page, (void *)data);
        font_set_face(RACE_FONT_8);
        font_set_mode(0);
        font_set_tint(0x808080);
    }
}
#endif
