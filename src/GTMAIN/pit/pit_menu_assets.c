#include "gt_config.h"
#include "gt_race_manifests.h"
#include "gt_crt.h"
#include "../tune_setting.h"
#include "../gtmain_internal.h"
#include "../gtmain_data_externs.h"

#if GT_LOCALE_JP
#else
typedef struct LangCfg {
    char pad_0[61];
    unsigned char lang;
} LangCfg;

unsigned char g_pitmenu_lang_uv[4][5][2] = {
    { { 0x00, 0x00 }, { 0x70, 0x00 }, { 0x00, 0x10 }, { 0x00, 0x20 }, { 0x90, 0x10 } },
    { { 0x90, 0x20 }, { 0x00, 0x30 }, { 0x70, 0x30 }, { 0x00, 0x40 }, { 0x90, 0x40 } },
    { { 0x00, 0x50 }, { 0x70, 0x50 }, { 0x00, 0x60 }, { 0x00, 0x70 }, { 0x90, 0x60 } },
    { { 0x90, 0x70 }, { 0x00, 0x80 }, { 0x70, 0x80 }, { 0x00, 0x90 }, { 0x90, 0x90 } },
};
#endif

#if GT_LOCALE_JP
#define PIT_UPLOAD_JP_FONT_CLUTS(h_arc, idx_i, idx_n, row_var, t_off) \
    (idx_n) += 6; \
    (row_var) = (idx_n)++; \
    g_gtmain_pit_font_clut_a = (row_var) << 6 | 0x20; \
    pack_decompress_entry((h_arc), (idx_i), (int)(g_gtmain_car_staging_buf_1 + (t_off)), 0); \
    tim_upload_image((g_gtmain_car_staging_buf_1 + (t_off)), (row_var) << 16 | 0x200, -1, 0x780200, -1, 0); \
    (idx_i)++; \
    (row_var) = (idx_n); \
    *(short *)&g_gtmain_pit_font_clut_b = (row_var) << 6 | 0x20; \
    pack_decompress_entry((h_arc), (idx_i), (int)(g_gtmain_car_staging_buf_1 + (t_off)), 0); \
    tim_upload_image((g_gtmain_car_staging_buf_1 + (t_off)), (row_var) << 16 | 0x200, -1, 0x240, -1, 0); \
    (idx_i)++
#else
#define PIT_UPLOAD_JP_FONT_CLUTS(h_arc, idx_i, idx_n, row_var, t_off) \
    ((void)(h_arc), (void)(idx_i), (void)(idx_n), (void)(row_var), (void)(t_off))
#endif

#if GT_LOCALE_WEST
#define PIT_UPLOAD_MID_TIM(h_arc, idx_i, t_off) \
    (idx_i)++; \
    pack_decompress_entry((h_arc), (idx_i), (int)(g_gtmain_car_staging_buf_1 + (t_off)), 0); \
    tim_upload_image((g_gtmain_car_staging_buf_1 + (t_off)), 0x1000240, -1, 0x1000240, -1, 0); \
    (idx_i)++
#else
#define PIT_UPLOAD_MID_TIM(h_arc, idx_i, t_off) \
    pack_decompress_entry((h_arc), (idx_i) + 1, (int)(g_gtmain_car_staging_buf_1 + (t_off)), 0); \
    tim_upload_image((g_gtmain_car_staging_buf_1 + (t_off)), 0x1000240, -1, 0x1000240, -1, 0)
#endif

void load_pit_menu_assets(void)
{
    int i;
    int n;
    int row;
    unsigned short clut;
    int x;
    int y;
    int h;
    unsigned short h2;
    int j;

    enum { tim_offset = TUNE_PIT_TIM_OFFSET };

    n = 0;
    cd_set_drive_mode(0x80);
    i = 0;
    j = 0;
    h = (int)cd_load_file_retry((char *)crt_getenv((int)"pitmenu.file"), g_gtmain_race_prim_pool_0, 0, 0);
    do {
        if (((PitSprite *)g_gtmain_frontend_icon_sprites)[j].page >= 16) {
            x = (((PitSprite *)g_gtmain_frontend_icon_sprites)[j].page - 16) << 6;
            y = 256;
        } else {
            x = ((PitSprite *)g_gtmain_frontend_icon_sprites)[j].page << 6;
            y = 0;
        }
        x += ((PitSprite *)g_gtmain_frontend_icon_sprites)[j].u / 4;
        y += ((PitSprite *)g_gtmain_frontend_icon_sprites)[j].v;
        if (((PitSprite *)g_gtmain_frontend_icon_sprites)[j].used) {
            row = n;
            clut = n << 6 | 0x20;
            n++;
        } else {
            row = 23;
            clut = 0x20;
        }
        ((PitSprite *)g_gtmain_frontend_icon_sprites)[j].uvclut = (unsigned char)((PitSprite *)g_gtmain_frontend_icon_sprites)[j].u | (unsigned char)((PitSprite *)g_gtmain_frontend_icon_sprites)[j].v << 8 | clut << 16;
        pack_decompress_entry(h, i, (int)(g_gtmain_car_staging_buf_1 + tim_offset), 0);
        i++;
        tim_upload_image((g_gtmain_car_staging_buf_1 + tim_offset), row << 16 | 0x200, -1, x | y << 16, -1, 0);
        j++;
    } while (i < 17);
    row = n;
    clut = n << 6 | 0x20;
    n++;
    pack_decompress_entry(h, i, (int)(g_gtmain_car_staging_buf_1 + tim_offset), 0);
    tim_upload_image((g_gtmain_car_staging_buf_1 + tim_offset), row << 16 | 0x200, -1, 0x214, -1, 0);
    i++;
    for (j = 0; j < 11; j++) {
        ((PitSprite *)g_gtmain_tuning_digit_and_cursor_sprites)[j].uvclut = (unsigned char)((PitSprite *)g_gtmain_tuning_digit_and_cursor_sprites)[j].u | (unsigned char)((PitSprite *)g_gtmain_tuning_digit_and_cursor_sprites)[j].v << 8 | clut << 16;
    }
    row = n;
    pack_decompress_entry(h, i, (int)(g_gtmain_car_staging_buf_1 + tim_offset), 0);
    tim_upload_image((g_gtmain_car_staging_buf_1 + tim_offset), row << 16 | 0x200, 0x70010, 0x380218, -1, 0);
    j = 0;
    h2 = (row + 5) << 6 | 0x20;
    do {
        clut = (n + j) << 6 | 0x20;
        g_gtos_tune_tab_icon_sprs[j * 2].uvclut = (unsigned char)g_gtos_tune_tab_icon_sprs[j * 2].u | (unsigned char)g_gtos_tune_tab_icon_sprs[j * 2].v << 8 | clut << 16;
        clut = h2;
        g_gtos_tune_tab_icon_sprs[j * 2 + 1].uvclut = (unsigned char)g_gtos_tune_tab_icon_sprs[j * 2 + 1].u | (unsigned char)g_gtos_tune_tab_icon_sprs[j * 2 + 1].v << 8 | clut << 16;
        j++;
    } while (j < 5);
    i++;
    PIT_UPLOAD_JP_FONT_CLUTS(h, i, n, row, tim_offset);
    pack_decompress_entry(h, i, (int)(g_gtmain_car_staging_buf_1 + tim_offset), 0);
    tim_upload_image((g_gtmain_car_staging_buf_1 + tim_offset), 0x1f001c0, -1, 0x10001c0, -1, 0);
    i++;
    pack_decompress_entry(h, i, (int)(g_gtmain_car_staging_buf_1 + tim_offset), 0);
    tim_upload_image((g_gtmain_car_staging_buf_1 + tim_offset), 0x1f00200, -1, 0x1000200, -1, 0);
    PIT_UPLOAD_MID_TIM(h, i, tim_offset);
    for (j = 0; j < 30; j++) {
        clut = (0x1ff - ((PitSprite *)g_gtmain_tune_diagram_sprites)[j].used) << 6 | 0x24;
        ((PitSprite *)g_gtmain_tune_diagram_sprites)[j].uvclut = (unsigned char)((PitSprite *)g_gtmain_tune_diagram_sprites)[j].u | (unsigned char)((PitSprite *)g_gtmain_tune_diagram_sprites)[j].v << 8 | clut << 16;
    }
#if GT_LOCALE_WEST
    pack_decompress_entry(h, i, (int)(g_gtmain_car_staging_buf_1 + tim_offset), 0);
    tim_upload_image((g_gtmain_car_staging_buf_1 + tim_offset), 0x00f00240, -1, 0x240, -1, 0);
    if (*(unsigned char *)&g_gtmain_eu_language_index >= 2) {
        for (j = 0; j < 5; j++) {
            LangCfg *cfg;
            ((PitSprite *)g_gtmain_frontend_icon_sprites)[j].page = 9;
            cfg = (LangCfg *)g_gtmain_runtime_lang_cfg;
            ((PitSprite *)g_gtmain_frontend_icon_sprites)[j].u = g_pitmenu_lang_uv[cfg->lang - 2][j][0];
            ((PitSprite *)g_gtmain_frontend_icon_sprites)[j].v = g_pitmenu_lang_uv[cfg->lang - 2][j][1];
            ((PitSprite *)g_gtmain_frontend_icon_sprites)[j].uvclut = (((PitSprite *)g_gtmain_frontend_icon_sprites)[j].uvclut & 0xffff0000) | ((unsigned char)((PitSprite *)g_gtmain_frontend_icon_sprites)[j].u | ((unsigned char)((PitSprite *)g_gtmain_frontend_icon_sprites)[j].v << 8));
        }
    }
    pack_decompress_entry(h, *(unsigned char *)&g_gtmain_eu_language_index + 24, (int)g_gtmain_pitmenu_locale_text_bank, 0);
#endif
}
