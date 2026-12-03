#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libetc.h>
#include "page_background.h"
#include "page_draw.h"
#include "page_node.h"
#include "gtmenu_internal.h"

void gtmenu_submit_frame(void);
void disp_draw_ot(int);

void flush_menu_frames(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        DrawSync(0);
        gtmenu_submit_frame();
        VSync(0);
        disp_draw_ot(1);
    }
}

extern MenuPageDocState g_gtmenu_page_doc_list;
extern short g_gtmenu_title_idle_frames;
extern unsigned short g_gtmenu_cur_page_id;
extern char g_gtmenu_cursor_vis_flags[4];

void free_link_area_groups(void);
void append_page_text(PageNode **list, char *text, int len);
void page_widgets_instantiate(void);
char *parse_tag_caption(void *list, char *src);
char *parse_tag_hr(struct PageNode **doc, unsigned char *p);
char *parse_tag_img(struct PageNode **doc, unsigned char *p);

void load_menu_page(char *page_name)
{
    PageNodeList *doc = *(PageNodeList **)&g_gtmenu_page_doc_list;
    char buf[4096];
    unsigned short len;

    flush_menu_frames();
    if (page_name != 0) {
        char *p;
        unsigned char c;
        reset_page_layout();
        set_background_state(1);
        page_widgets_free();
        if (g_gtmenu_page_doc_list.has_hit_rects != 0) {
            page_invalidate_hit_rects();
        }
        if (g_gtmenu_cur_page_id != 7) {
            shop_lists_clear();
            car_list_load_for_page(g_gtmenu_cur_page_id);
        }
        free_page_anchors();
        free_link_area_groups();
        if (doc != 0) {
            free_page_nodes();
        } else {
            doc = alloc_page_node_list();
            doc->tail = 0;
            doc->head = 0;
            *(PageNodeList **)&g_gtmenu_page_doc_list = doc;
        }
        clear_back_page();
        p = (char *)load_menu_resource_by_name(page_name);
        p += 0x10;
        while (*p != 0) {
            c = *(unsigned char *)p;
            switch (c & 0x7f) {
            case PAGE_TAG_ANCHOR: p = (char *)parse_tag_anchor((struct PageNode **)doc, (unsigned char *)p); break;
            case PAGE_TAG_AREA: p = parse_tag_area(doc, p); break;
            case PAGE_TAG_BASEFONT: p = parse_tag_basefont(p); break;
            case PAGE_TAG_BODY: p = parse_tag_body((struct PageNode **)doc, p); break;
            case PAGE_TAG_BR: p = (char *)parse_tag_br((struct PageNode **)doc, (unsigned char *)p); break;
            case PAGE_TAG_CAPTION: p = parse_tag_caption(doc, p); break;
            case PAGE_TAG_DIV: p = parse_tag_div(p); break;
            case PAGE_TAG_DL: p = parse_tag_dl(p); break;
            case PAGE_TAG_FONT: p = parse_tag_font(doc, p); break;
            case PAGE_TAG_HEADING: p = parse_tag_heading(doc, p); break;
            case PAGE_TAG_FRAMESET: p = (char *)parse_tag_frameset(doc, (unsigned char *)p); break;
            case PAGE_TAG_HR: p = parse_tag_hr((struct PageNode **)doc, (unsigned char *)p); break;
            case PAGE_TAG_IMG: p = parse_tag_img((struct PageNode **)doc, (unsigned char *)p); break;
            case PAGE_TAG_LIST_ITEM: p = (char *)parse_tag_list_item((unsigned char *)p); break;
            case PAGE_TAG_SKIP_BYTE: p = parse_tag_skip_byte(p); break;
            case PAGE_TAG_PARAGRAPH: p = parse_tag_paragraph((struct PageNode **)doc, p); break;
            case PAGE_TAG_TABLE: p = parse_tag_table((struct PageNode **)doc, p); break;
            case PAGE_TAG_TD: p = parse_tag_td(p); break;
            case PAGE_TAG_TH: p = parse_tag_th(p); break;
            case PAGE_TAG_TR: p = parse_tag_tr((unsigned char *)p); break;
            case PAGE_TAG_UL: p = parse_tag_ul((unsigned char *)p); break;
            case PAGE_TAG_OL: p = parse_tag_ol((unsigned char *)p); break;
            case PAGE_TAG_MAP: p = parse_tag_map(p); break;
            case PAGE_TAG_TEXT:
                p = (char *)read_page_string((unsigned char *)(p + 1), buf, &len);
                append_page_text((struct PageNode **)doc, buf, len);
                break;
            default:
                append_page_tag_node((struct PageNode **)doc, (unsigned char)*p++);
                break;
            }
        }
        if (g_gtmenu_page_pending_bg_node != 0) {
            append_page_node((struct PageNode **)doc, (struct PageNode *)g_gtmenu_page_pending_bg_node);
        }
        *(PageNodeList **)&g_gtmenu_page_doc_list = doc;
        g_gtmenu_cursor_vis_flags[0] = 0;
        if (((unsigned char *)g_gtmenu_cursor_vis_flags)[2] != 0) {
            set_cursor_visibility(0, 0);
            reset_cursor_timer();
        }
        if (g_gtmenu_cur_page_id == 0x28f) {
            g_gtmenu_title_idle_frames = 0;
        }
        page_widgets_instantiate();
        delay_pad_input();
    }
}
