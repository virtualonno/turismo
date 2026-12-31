#ifndef GT_SCREENS_DECLS_H
#define GT_SCREENS_DECLS_H

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "screens/choice.h"
#include "graphics/texture_sprite.h"

struct GTScreenDescriptor;

extern TextureSprite k_gtos_analog_gauge_cursor_sprite;
extern struct GTScreenDescriptor k_gtos_clear_info_screen_desc;
extern TextureSprite k_gtos_ctrl_button_sprites[33];
extern void confirm_open(int kind, int subject_text, int return_page, int subject_kind);
extern void *g_gtmain_pause_active_list_ptr;
extern char g_gtmain_pause_blink_frame;
extern RECT g_gtmain_pause_menu_box;
extern void draw_race_menu_names(int ot, int x, int y, int shade, int show_course);
extern int g_gtos_title_idle_demo_timer;
extern void gtos_main_loop(void);

#endif
