#include "gt_config.h"
#include "../gtos_internal.h"
#include "../carcade.h"
#include <sys/types.h>
#include <stdio.h>
#include "cd/cd_decls.h"
#include "gt_crt.h"
#include "../memcard/memory_card_state.h"
#include "../gtos_domain_decls.h"

#if GT_LOCALE_WEST

int language_select_enter(void)
{
    shell_xa_play(6);
    return 0;
}
#endif

/* Loads the language screen's picture and the chosen language's text from
   the arcade archive. */
#if GT_LOCALE_WEST

struct ArchiveHeader;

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

#if GT_LOCALE_WEST
struct GTScreenDescriptor g_gtos_auto_load_screen = {
    0x200, (char *)k_gtos_lang_screen_empty_title_us, auto_load_update, auto_load_draw,
    auto_load_enter, menu_screen_noop, 0xf
};
struct GTScreenDescriptor g_gtos_lang_select_screen_us = {
    0x200, (char *)k_gtos_lang_screen_empty_title_us, language_select_update, language_select_draw,
    language_select_enter, menu_screen_noop, 0xf
};
struct GTScreenDescriptor;
struct MenuContext;
struct GTScreenDescriptor;

int language_select(int skip_language)
{
    g_gtos_lang_select_skip_flag = skip_language;
    root_screen_set_child((int)&g_gtos_auto_load_screen);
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
