#include "archive.h"
#include "gt_crt.h"
#include "menu_browser_config.h"
#include "resource_name_index.h"
#include "gtmenu_internal.h"

void init_menu_config(void)
{
    g_gtmenu_browser_config.cursor_settle_frames = 2;
    g_gtmenu_browser_config.ot_len = 0x801;
    g_gtmenu_browser_config.prim_buf_size = 0x4000;
    g_gtmenu_browser_config.screen_w = 640;
#ifdef VERSION_EU
    g_gtmenu_browser_config.screen_h = 512;
#else
    g_gtmenu_browser_config.screen_h = 480;
#endif
    g_gtmenu_browser_config.viewport_w = 640;
    g_gtmenu_browser_config.viewport_h = 56;
    g_gtmenu_browser_config.page_left = 10;
    g_gtmenu_browser_config.page_right = 630;
    g_gtmenu_browser_config.page_top = 42;
#ifdef VERSION_EU
    g_gtmenu_browser_config.page_bottom = 502;
#else
    g_gtmenu_browser_config.page_bottom = 470;
#endif
    g_gtmenu_browser_config.body_font_w = 16;
    g_gtmenu_browser_config.body_font_h = 16;
    g_gtmenu_browser_config.body_font_dy = 3;
    g_gtmenu_browser_config.body_font_attr = 5;
    g_gtmenu_browser_config.h1_font_w = 32;
    g_gtmenu_browser_config.h1_font_h = 32;
    g_gtmenu_browser_config.h2_font_w = 28;
    g_gtmenu_browser_config.h2_font_h = 28;
    g_gtmenu_browser_config.h3_font_w = 24;
    g_gtmenu_browser_config.h3_font_h = 24;
    g_gtmenu_browser_config.h4_font_w = 20;
    g_gtmenu_browser_config.h4_font_h = 20;
    g_gtmenu_browser_config.h5_font_w = 18;
    g_gtmenu_browser_config.h5_font_h = 18;
    g_gtmenu_browser_config.hr_height = 4;
    g_gtmenu_browser_config.table_border = 2;
    g_gtmenu_browser_config.cell_padding = 2;
    g_gtmenu_browser_config.cell_spacing = 2;
    g_gtmenu_browser_config.cursor_area_w = 624;
#ifdef VERSION_EU
    g_gtmenu_browser_config.cursor_area_h = 480;
#else
    g_gtmenu_browser_config.cursor_area_h = 448;
#endif
    g_gtmenu_browser_config.icon_texture_x = 984;
    g_gtmenu_browser_config.icon_texture_y = 384;
    g_gtmenu_browser_config.icon_clut_x = 640;
    g_gtmenu_browser_config.icon_clut_y = 480;
    g_gtmenu_browser_config.alternate_clut_x = 672;
    g_gtmenu_browser_config.alternate_clut_y = 480;
    g_gtmenu_browser_config.bg_image_x = 640;
    g_gtmenu_browser_config.bg_image_y = 0;
    g_gtmenu_browser_config.bg_clut_x = 640;
    g_gtmenu_browser_config.bg_clut_y = 481;
    g_gtmenu_browser_config.glyph_cache_x = 832;
    g_gtmenu_browser_config.glyph_cache_y = 256;
    g_gtmenu_browser_config.glyph_clut_x = 640;
    g_gtmenu_browser_config.glyph_clut_y = 511;
    g_gtmenu_browser_config.region_x = 0;
    g_gtmenu_browser_config.region_y = 50;
    g_gtmenu_browser_config.region_w = 400;
    g_gtmenu_browser_config.region_h = 240;
    crt_strcpy(g_gtmenu_browser_config.strs[0], crt_getenv("menu.cursor"));
    crt_strcpy(g_gtmenu_browser_config.strs[1], crt_getenv("menu.shortcut"));
    crt_strcpy(g_gtmenu_browser_config.strs[2], "bgmap");
    crt_strcpy(g_gtmenu_browser_config.strs[3], "MAP.htm");
    crt_strcpy(g_gtmenu_browser_config.strs[4], "title.htm");
    crt_strcpy(g_gtmenu_browser_config.strs[5], "GAMEMODE.htm");
    crt_strcpy(g_gtmenu_browser_config.strs[6], "MAP.htm");
    crt_strcpy(g_gtmenu_browser_config.strs[7], "HOME.htm");
    crt_strcpy(g_gtmenu_browser_config.strs[8], "H_SAV.htm");
    crt_strcpy(g_gtmenu_browser_config.strs[9], "GTF.htm");
    crt_strcpy(g_gtmenu_browser_config.strs[10], "NAMEENTRY.htm");
    crt_strcpy(g_gtmenu_browser_config.strs[11], "ARCADE");
    crt_strcpy(g_gtmenu_browser_config.strs[12], "vs.htm");
    crt_strcpy(g_gtmenu_browser_config.strs[13], "exit.htm");
    crt_strcpy(g_gtmenu_browser_config.strs[14], "FORWARD.htm");
    crt_strcpy(g_gtmenu_browser_config.strs[15], "BACK.htm");
}

extern ResourceNameIndex g_gtmenu_html_name_index;

void *load_menu_resource_by_name(const char *res_name)
{
    int v = find_resource_name(&g_gtmenu_html_name_index, (char *)res_name);

    g_gtmenu_last_html_arc_idx = v;
    return (void *)decompress_archive_entry(g_gtmenu_html_arc_base, v, g_gtmenu_html_decomp_buf, 0);
}

static int load_menu_resource_by_id(int entry_index)
{
    g_gtmenu_last_html_arc_idx = entry_index;
    return decompress_archive_entry(g_gtmenu_html_arc_base, entry_index, (int)g_gtmenu_html_decomp_buf, 0);
}

/* Indexes the HTML page names held in menu_raw.arc and locates its HTML page
   archive. */


void init_menu_resource_archive(void)
{
    int names_raw;
    int pages_raw;

    /* menu_raw.arc is a "@(#)GT-ARC": entries 0 (the page names) and 5 (the page archive). */
    names_raw = g_gtmenu_raw_arc_base;
    build_resource_name_index(&g_gtmenu_html_name_index, (char *)(names_raw + ((ArchiveHeader *)names_raw)->entries[0].offset));
    pages_raw = g_gtmenu_raw_arc_base;
    g_gtmenu_html_arc_base = pages_raw + ((ArchiveHeader *)pages_raw)->entries[5].offset;
}
