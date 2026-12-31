#ifndef GT_GTMENU_DOMAIN_DECLS_H
#define GT_GTMENU_DOMAIN_DECLS_H

#include "gt_config.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "carinf_db.h"
#include "car/car_model_load.h"
#include "rotary_car.h"
#include "page_layout_types.h"
#include "menu_font.h"
#include "garage_save.h"
#include "page_node.h"
#include "gtmenu_internal.h"
#include "menu_event.h"
#include "input/player_pad.h"
#include "car_list.h"
#include "carinfo.h"
#include "page_widget.h"
#include "tuning/car_setup.h"

struct MenuCarRequest;

extern int get_car_color_name(int car, int code, CarinfDb *db);
extern int car_preview_color_count_gtmenu(int car_slot);
extern int car_preview_get_color_gtmenu(int car_slot);
extern void car_preview_next_color_gtmenu(int car_slot);
extern int car_preview_open_gtmenu(struct MenuCarRequest *request, struct CarPreviewViewportRect r, int racing_mod, int load_flags);
extern void car_preview_set_viewport(unsigned short *viewport);
extern short g_gtmenu_showroom_cam_pitch;
extern short g_gtmenu_showroom_color_idx;
extern CarModelLoadEntry g_gtmenu_car_preview_slots[16];
extern TextExtent measure_text_control(TextExtent extent, unsigned char code);
extern void load_packed_tpage_tex(MenuFontPage *font, unsigned int page, unsigned char *src);
extern int measure_kerned_string(MenuFont *font, char *str);
extern void save_pack_buffer(GarageSave *save);
extern void save_unpack_car_ids(GarageSave *save);
extern int get_race_trophy(int cup);
extern void append_page_text(PageNode **list, char *text, int len);
extern void begin_page_anchor(MenuNode *node);
extern struct MenuBoundingRect circle_to_bounding_rect(int pt, int r);
extern int point_in_rect(RECT *rect, DVECTOR *point);
extern void menu_default_event(MenuEvent *event);
extern void apply_page_tag(TagNode *node);
extern void draw_page_box(u_long *ot, PageBox *box);
extern void draw_page_table(unsigned int *ot, PageTable **table_p);
extern void draw_page_image_or_bg(unsigned int *ot, PageImage *node);
extern void draw_page_text(unsigned int *ot, PageTextDrawNode **node_p);
extern int send_pad_event(PadState *pad, int port);
extern char *part_format_name(CarListItem *part, int short_only);
extern void carinfo_more_event(MenuEvent *event);
extern int carinfo_buy_car(void);
extern int carinfo_open_list(CarListItem *item, int return_page);
extern CreatedList dealer_list_create(PageWidget *widget);
extern void set_car_model_rect(int *box);
extern CreatedList list_garage_create(PageWidget *element);
extern CreatedList create_parts_scroll_list(PageWidget *bounds);
extern char *trade_garage_get_car(int idx);
extern CreatedList trade_list_create(PageWidget *widget, int keep);


extern void car_logo_reset(void);
extern void init_menu_config(void);
extern void init_menu_resource_archive(void);
extern void load_background_tim(int *tim, unsigned int clut_xy, unsigned int img_xy);
extern void load_menu_icons(void);
#if GT_LOCALE_WEST
#define MENU_IMG_OPEN_PARAMS int index
#else
#define MENU_IMG_OPEN_PARAMS void
#endif
extern void menu_img_open(MENU_IMG_OPEN_PARAMS);
extern void menu_seq_init(void);
extern void save_load_darken_other(int, int, int);
extern int save_load_draw_checking(int ot);
extern void save_load_draw_choice(int, int);
extern int save_load_hide_other(int, int, int);
extern void set_part_settings(TuneCar *settings, int table, void *data);
extern TextExtent measure_text_span(TextExtent, char *);
extern void apply_loaded_save_us(int save_buf);

#endif
