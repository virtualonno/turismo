#if defined(VERSION_US) || defined(VERSION_EU)
void shell_xa_play(int track_id);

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
struct ArchiveHeader;
void cd_set_mode(unsigned char mode);
void *archive_read_header(char *path, int *out_lba, void *buf, unsigned int size);
void *archive_read_entry(char *path, struct ArchiveHeader *hdr, int base_lba, int index, void *dst, unsigned int size);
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
    name = crt_getenv((int)file);
    index = (CarcadeIndex *)archive_read_header((char *)name, &base, g_gtos_eu_mc_save_area, 0x1000);
    size = index->entries[22].unpacked_size;
    path = crt_getenv((int)file);
    tim = g_gtos_eu_shared_scratch_buf;
    align = -4;
    archive_read_entry((char *)path, (struct ArchiveHeader *)index, base, 22, tim, size + 3 & align);
    load_tim((int *)tim, 0xff0300, -1, 0x300, -1, 1);
    entry = (g_gtos_eu_selected_language << 1) + 11;
    size = index->entries[entry].unpacked_size;
    text_path = crt_getenv((int)file);
    archive_read_entry((char *)text_path, (struct ArchiveHeader *)index, base, entry, g_gtos_localized_text_buf, size + 3 & align);
}
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
#include <sys/types.h>
#include <stdio.h>
extern char g_gtos_lang_select_state_us[];
extern char g_gtos_lang_select_skip_flag;
#ifdef VERSION_US
extern const char k_gtos_lang_screen_empty_title_us[];
int auto_load_update(void);
int auto_load_draw(unsigned int *ot, int x, int y, int draw_state, int fade);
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
extern const char k_gtos_lang_screen_empty_title_us[];
int auto_load_update(void);
int auto_load_draw(unsigned int *ot, int x, int y, int draw_state, int fade);
int auto_load_enter(void);
int menu_screen_noop(void);
int language_select_update(void);
int language_select_draw_eu(unsigned int *ot, int x, int y, int fb_y, int fade);
int language_select_enter(void);
void *g_gtos_auto_load_screen[7] = {
    (void *)0x200, (void *)k_gtos_lang_screen_empty_title_us, (void *)auto_load_update, (void *)auto_load_draw,
    (void *)auto_load_enter, (void *)menu_screen_noop, (void *)0xf
};
void *g_gtos_lang_select_screen_us[7] = {
    (void *)0x200, (void *)k_gtos_lang_screen_empty_title_us, (void *)language_select_update, (void *)language_select_draw_eu,
    (void *)language_select_enter, (void *)menu_screen_noop, (void *)0xf
};
#endif
struct GTScreenDescriptor;
extern struct GTScreenDescriptor g_gtos_root_screen;
extern char g_gtos_lang_select_menu_ctx_buf[];
struct MenuContext;
struct GTScreenDescriptor;
void language_select_load(void);
void root_screen_set_child(int);
void menu_first_screen(struct MenuContext *menu, struct GTScreenDescriptor *screen);
int menu_run(void);
void music_file_init(void);
void cd_pause(int);

int language_select(int skip_language)
{
    g_gtos_lang_select_skip_flag = skip_language;
    root_screen_set_child((int)g_gtos_auto_load_screen);
    menu_first_screen((struct MenuContext *)g_gtos_lang_select_menu_ctx_buf, &g_gtos_root_screen);
    language_select_load();
    music_file_init();
    cd_pause(1);
    menu_run();
    cd_pause(1);
    printf("language select : %d\n", g_gtos_lang_select_state_us[0]);
    return g_gtos_lang_select_state_us[0];
}
#endif
