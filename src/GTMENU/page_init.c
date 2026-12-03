#include "gt_crt.h"
#include "page_draw.h"

extern MenuPageDocState g_gtmenu_page_doc_list;
extern PageBodyFontConfig g_gtmenu_page_body_font_cfg;
extern int g_gtmenu_nav_rects;
extern int g_gtmenu_nav_rect_count;


void init_page_layout(void)
{
    crt_memset(&g_gtmenu_page_doc_list, 0, sizeof(g_gtmenu_page_doc_list));
    g_gtmenu_nav_rects = 0;
    g_gtmenu_nav_rect_count = 0;
    g_gtmenu_page_doc_list.font_w = g_gtmenu_page_body_font_cfg.w;
    g_gtmenu_page_doc_list.has_hit_rects = 0;
    g_gtmenu_page_doc_list.font_h = g_gtmenu_page_body_font_cfg.h;
    g_gtmenu_page_doc_list.font_dy = g_gtmenu_page_body_font_cfg.dy;
    g_gtmenu_page_doc_list.font_attr = g_gtmenu_page_body_font_cfg.f6;
}
