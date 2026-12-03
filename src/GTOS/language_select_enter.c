#if defined(VERSION_US) || defined(VERSION_EU)
void shell_xa_play();

int language_select_enter(void)
{
    shell_xa_play(6);
    return 0;
}
#endif

/* Loads the language screen's picture and the chosen language's text from
   the arcade archive. */
#if defined(VERSION_US) || defined(VERSION_EU)
#include "carcade.h"

extern char g_gtos_localized_text_buf[];
extern unsigned char g_gtos_eu_selected_language;
extern char g_gtos_eu_shared_scratch_buf[];
extern char g_gtos_eu_mc_save_area[];
void cd_set_mode(unsigned char mode);
CarcadeIndex *arc_load_index();
int arc_load_entry();
void load_tim(int *tim, int clut_xy, int clut_wh, int image_xy, int image_wh, int image_first);
int crt_getenv(int name);

void language_select_load(void)
{
    char *file;
    int name;
    CarcadeIndex *index;
    int base;
    int path;
    char *tim;
    int size;
    int entry;
    int text_path;
    int align;

    cd_set_mode(0x80);
    file = "arcade2.file";
    name = crt_getenv(file);
    index = arc_load_index(name, &base, g_gtos_eu_mc_save_area, 0x1000);
    size = index->entries[22].f8;
    path = crt_getenv(file);
    tim = g_gtos_eu_shared_scratch_buf;
    align = -4;
    arc_load_entry(path, index, base, 22, tim, size + 3 & align);
    load_tim(tim, 0xff0300, -1, 0x300, -1, 1);
    entry = (g_gtos_eu_selected_language << 1) + 11;
    size = index->entries[entry].f8;
    text_path = crt_getenv(file);
    arc_load_entry(text_path, index, base, entry, g_gtos_localized_text_buf, size + 3 & align);
}
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
#include <sys/types.h>
#include <stdio.h>
extern char g_gtos_lang_select_state_eu[];
extern char g_gtos_lang_select_skip_flag;
#ifdef VERSION_US
extern const char k_gtos_lang_screen_empty_title_us[];
int auto_load_update(void);
int auto_load_draw(int ot, int x, int y, int unused, int fade);
int auto_load_enter(void);
int menu_screen_noop(void);
int language_select_update(void);
int language_select_draw_us(unsigned int *ot, int x, int y, int fb_y, int fade);
int language_select_enter(void);
void *g_gtos_auto_load_screen[7] = {
    (void *)0x200, (void *)k_gtos_lang_screen_empty_title_us, (void *)auto_load_update, (void *)auto_load_draw,
    (void *)auto_load_enter, (void *)menu_screen_noop, (void *)0xf
};
void *g_gtos_lang_select_screen_us[7] = {
    (void *)0x200, (void *)k_gtos_lang_screen_empty_title_us, (void *)language_select_update, (void *)language_select_draw_us,
    (void *)language_select_enter, (void *)menu_screen_noop, (void *)0xf
};
#else
extern const char k_gtos_lang_screen_empty_title_eu[];
int auto_load_update(void);
int auto_load_draw(unsigned int *ot, int x, int y, int draw_state, int fade);
int auto_load_enter(void);
int menu_screen_noop(void);
int language_select_update(void);
int language_select_draw_eu(unsigned int *ot, int x, int y, int fb_y, int fade);
int language_select_enter(void);
void *g_gtos_auto_load_screen[7] = {
    (void *)0x200, (void *)k_gtos_lang_screen_empty_title_eu, (void *)auto_load_update, (void *)auto_load_draw,
    (void *)auto_load_enter, (void *)menu_screen_noop, (void *)0xf
};
void *g_gtos_lang_select_screen_eu[7] = {
    (void *)0x200, (void *)k_gtos_lang_screen_empty_title_eu, (void *)language_select_update, (void *)language_select_draw_eu,
    (void *)language_select_enter, (void *)menu_screen_noop, (void *)0xf
};
#endif
extern char g_gtos_root_screen_western[];
extern char g_gtos_lang_select_menu_ctx_buf[];
void language_select_load(void);
void root_screen_set_child(int);
void menu_first_screen(int, int);
int menu_run(void);
void music_file_init(void);
void cd_pause(int);

int language_select(int skip_language)
{
    g_gtos_lang_select_skip_flag = skip_language;
    root_screen_set_child((int)g_gtos_auto_load_screen);
    menu_first_screen((int)g_gtos_lang_select_menu_ctx_buf, (int)g_gtos_root_screen_western);
    language_select_load();
    music_file_init();
    cd_pause(1);
    menu_run();
    cd_pause(1);
    printf("language select : %d\n", g_gtos_lang_select_state_eu[0]);
    return g_gtos_lang_select_state_eu[0];
}
#endif
