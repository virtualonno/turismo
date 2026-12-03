#include "gtos_internal.h"

typedef struct TexInfo TexInfo;
extern char k_gtos_credits_font_gfx_blob[];
void bmp_font_select(int font);
void font_set_code(int code);
void bmp_font_set_color(unsigned int rgb);
void font_upload_atlas(TexInfo *font, unsigned int page, void *src);

void font_init_alias(int page)
{
    font_upload_atlas((TexInfo *)g_gtos_font_state, page, k_gtos_credits_font_gfx_blob);
    bmp_font_select(1);
    font_set_code(0);
    bmp_font_set_color(0x808080);
}
