#ifndef GT_MENU_DECLS_H
#define GT_MENU_DECLS_H

#include <sys/types.h>
#include <libgte.h>
#include <libapi.h>
#include <libgpu.h>

struct CursorRectListBuf;
struct MenuEvent;
struct GtmenuActiveEventHandler {
    void (*callback)(struct MenuEvent *);
};
typedef struct {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
} PageRect;
struct ScrollListObject;
struct ScrollListRect;

extern void set_cursor_rect_list(struct CursorRectListBuf *rect_list);
extern void cursor_snap_to_rect(int idx);
extern void flush_menu_frames(void);
extern void load_menu_page(char *page_name);
extern void free_link_area_groups(void);
extern void menu_frame_step(int buffer_select);
extern int g_gtmenu_idle_input_ticks;
extern int g_gtmenu_pad0_reset_pending;
extern int g_gtmenu_pad1_port_cached;
extern int menu_seq_find(char *name);
extern void draw_game_day(int ot);
extern void init_page_layout(void);
extern void page_widgets_instantiate(void);
extern void page_widgets_reset(void);
extern void draw_cached_glyph(unsigned short code, P_TAG *ot, unsigned int xy, unsigned int size, int mode);
extern int rect_contains_point(RECT r, short px, short py);
extern char *page_id_to_name(int id);
extern void page_open_carinfo(int page_id);
extern char *parse_tag_caption(void *list, char *src);
extern int g_gtmenu_text_brightness_scale;
extern void scroll_list_activate_gtmenu(int input_mode);
extern struct ScrollListObject *scroll_list_create_gtmenu(struct ScrollListRect *r, int list_ptr, char price_mode);
extern void scroll_list_set_slot_gtmenu(int widget_ptr, int slot_index);
extern void scroll_list_draw_divider(int ot, int x, int y, int w, int h);
extern void draw_selection_bar(int ot, int x, int y, int w, int slow);

#endif
