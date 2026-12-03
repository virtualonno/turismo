#include "page_background.h"
#include "page_draw.h"

typedef struct {
    int f0;
    int f4;
} MenuPageDocNode;


extern MenuPageDocState g_gtmenu_page_doc_list;
extern short g_gtmenu_title_idle_frames;
extern unsigned short g_gtmenu_cur_page_id;
extern char g_gtmenu_cursor_vis_flags[4];

void shop_lists_clear();
void car_list_load_for_page(int page_id);
void page_invalidate_hit_rects();
void page_widgets_instantiate();
void page_widgets_free();
void flush_menu_frames();
void free_page_nodes();
void free_page_anchors();
int load_menu_resource_by_name(int res_name);
void delay_pad_input();
void clear_back_page();
void reset_page_layout();
void set_background_state(char state);
void free_link_area_groups();
int alloc_page_node_list();
unsigned char *parse_tag_anchor(int doc, unsigned char *p);
char *parse_tag_area(void *doc, char *p);
int parse_tag_basefont(char *p);
char *parse_tag_body(int list, char *stream);
unsigned char *parse_tag_br(void *list, unsigned char *src);
char *parse_tag_caption(void *list, char *src);
char *parse_tag_div(char *src);
int parse_tag_dl(int cursor);
int parse_tag_font(void *doc, char *p);
char *parse_tag_heading(void *list, char *src);
unsigned char *parse_tag_frameset(int unused, unsigned char *p);
char *parse_tag_hr(int doc, unsigned char *p);
char *parse_tag_img(int doc, unsigned char *p);
unsigned char *parse_tag_list_item(unsigned char *data);
int parse_tag_skip_byte(int cursor);
char *parse_tag_paragraph(void *list, char *src);
char *parse_tag_table(int doc, char *data);
char *parse_tag_td(char *p);
char *parse_tag_th(char *p);
char *parse_tag_tr(unsigned char *p);
char *parse_tag_ul(unsigned char *p);
char *parse_tag_ol(unsigned char *p);
char *parse_tag_map(char *p);
unsigned char *read_page_string(unsigned char *src, char *dst, unsigned short *len_out);
void append_page_text(int list, char *text, int len);
void append_page_tag_node(int list, unsigned char tag);
int append_page_node(int list, int node);
void set_cursor_visibility(int flag1, int flag0);
void reset_cursor_timer();

enum {
    PAGE_TAG_ANCHOR = 1,
    PAGE_TAG_AREA = 5,
    PAGE_TAG_BASEFONT = 9,
    PAGE_TAG_BODY = 0xd,
    PAGE_TAG_BR = 0xe,
    PAGE_TAG_CAPTION = 0xf,
    PAGE_TAG_DIV = 0x17,
    PAGE_TAG_DL = 0x18,
    PAGE_TAG_FONT = 0x1b,
    PAGE_TAG_HEADING = 0x1c,
    PAGE_TAG_FRAMESET = 0x1e,
    PAGE_TAG_HR = 0x27,
    PAGE_TAG_IMG = 0x29,
    PAGE_TAG_MAP = 0x2f,
    PAGE_TAG_OL = 0x33,
    PAGE_TAG_SKIP_BYTE = 0x34,
    PAGE_TAG_PARAGRAPH = 0x35,
    PAGE_TAG_LIST_ITEM = 0x3a,
    PAGE_TAG_TABLE = 0x40,
    PAGE_TAG_TD = 0x41,
    PAGE_TAG_TEXT = 0x42,
    PAGE_TAG_TH = 0x44,
    PAGE_TAG_TR = 0x46,
    PAGE_TAG_UL = 0x49
};

void load_menu_page(char *page_name)
{
    MenuPageDocNode *doc = *(MenuPageDocNode **)&g_gtmenu_page_doc_list;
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
            doc = (MenuPageDocNode *)alloc_page_node_list();
            doc->f4 = 0;
            doc->f0 = 0;
            *(MenuPageDocNode **)&g_gtmenu_page_doc_list = doc;
        }
        clear_back_page();
        p = (char *)load_menu_resource_by_name(page_name);
        p += 0x10;
        while (*p != 0) {
            c = *(unsigned char *)p;
            switch (c & 0x7f) {
            case PAGE_TAG_ANCHOR: p = (char *)parse_tag_anchor(doc, p); break;
            case PAGE_TAG_AREA: p = parse_tag_area(doc, p); break;
            case PAGE_TAG_BASEFONT: p = (char *)parse_tag_basefont(p); break;
            case PAGE_TAG_BODY: p = parse_tag_body(doc, p); break;
            case PAGE_TAG_BR: p = (char *)parse_tag_br(doc, p); break;
            case PAGE_TAG_CAPTION: p = (char *)parse_tag_caption(doc, p); break;
            case PAGE_TAG_DIV: p = parse_tag_div(p); break;
            case PAGE_TAG_DL: p = (char *)parse_tag_dl(p); break;
            case PAGE_TAG_FONT: p = (char *)parse_tag_font(doc, p); break;
            case PAGE_TAG_HEADING: p = parse_tag_heading(doc, p); break;
            case PAGE_TAG_FRAMESET: p = (char *)parse_tag_frameset(doc, p); break;
            case PAGE_TAG_HR: p = parse_tag_hr(doc, p); break;
            case PAGE_TAG_IMG: p = parse_tag_img(doc, p); break;
            case PAGE_TAG_LIST_ITEM: p = (char *)parse_tag_list_item(p); break;
            case PAGE_TAG_SKIP_BYTE: p = (char *)parse_tag_skip_byte(p); break;
            case PAGE_TAG_PARAGRAPH: p = parse_tag_paragraph(doc, p); break;
            case PAGE_TAG_TABLE: p = parse_tag_table(doc, p); break;
            case PAGE_TAG_TD: p = parse_tag_td(p); break;
            case PAGE_TAG_TH: p = parse_tag_th(p); break;
            case PAGE_TAG_TR: p = parse_tag_tr(p); break;
            case PAGE_TAG_UL: p = parse_tag_ul(p); break;
            case PAGE_TAG_OL: p = parse_tag_ol(p); break;
            case PAGE_TAG_MAP: p = parse_tag_map(p); break;
            case PAGE_TAG_TEXT:
                p = (char *)read_page_string(p + 1, buf, &len);
                append_page_text(doc, buf, len);
                break;
            default:
                append_page_tag_node(doc, (unsigned char)*p++);
                break;
            }
        }
        if (g_gtmenu_page_pending_bg_node != 0) {
            append_page_node(doc, g_gtmenu_page_pending_bg_node);
        }
        *(MenuPageDocNode **)&g_gtmenu_page_doc_list = doc;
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
