#ifndef SCROLL_LIST_DRAW_H
#define SCROLL_LIST_DRAW_H

struct ScrollListObject;
struct ScrollListRect;
extern int g_gtmenu_text_brightness_scale;
extern void scroll_list_activate_gtmenu(int input_mode);
extern struct ScrollListObject *scroll_list_create_gtmenu(struct ScrollListRect *r, int list_ptr, char price_mode);
extern void scroll_list_set_slot_gtmenu(int widget_ptr, int slot_index);

#endif
