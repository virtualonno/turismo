#include <sys/types.h>
#include <stdio.h>
#include "gt_crt.h"
#include "carcade.h"
#include "gtos_internal.h"

extern struct CarcadeTexHdr g_gtos_p1_car_tex_buf;
#if defined(VERSION_US) || defined(VERSION_EU)
extern unsigned char g_gtos_us_selected_language;
extern char g_gtos_localized_course_str_buf[];
extern char g_gtos_loc_strings_buf[];
#endif

int cd_load_file_retry(int, int, int, int);
void cd_set_mode(unsigned char);
void arc_unpack_entry(int, int, int, int);
void load_tim(int *, int, int, int, int, int);
void load_texture_page();
void load_car_clut(unsigned char *, int, int);
void car_model_relocate();

void shell_load_arcade2_assets(int replay)
{
    short index = 4;
    struct CarcadeTexHdr *tex = &g_gtos_p1_car_tex_buf;
    int clut, count, i;
    int archive;

    cd_set_mode(0x80);
    if (replay)
        index = 5;

    archive = cd_load_file_retry(crt_getenv((int)"arcade2.file"), (int)g_gtos_arcade_archive_buf, 0, 0);
    arc_unpack_entry(archive, index, (int)g_gtos_p1_car_model_buf, 0);
    load_tim((int *)g_gtos_p1_car_model_buf, 0xff0300, -1, 0x300, -1, 1);
    arc_unpack_entry(archive, 0, (int)g_gtos_p1_car_model_buf, 0);
    load_tim((int *)g_gtos_p1_car_model_buf, 0x1f00240, -1, 0x1000240, -1, 1);
    arc_unpack_entry(archive, 1, (int)g_gtos_p1_car_model_buf, 0);
    load_tim((int *)g_gtos_p1_car_model_buf, 0x1f00380, -1, 0x1000340, -1, 1);
    arc_unpack_entry(archive, 3, (int)tex, 0);
    load_texture_page((int)tex, 21);
    clut = 256;
    count = tex->count;
    for (i = 0; i < count; i++) {
        load_car_clut((unsigned char *)tex, (clut << 6) | 0x18, i);
        clut += 4;
    }
    arc_unpack_entry(archive, 2, (int)g_gtos_p1_car_model_buf, 0);
    car_model_relocate(g_gtos_p1_car_model_buf, 21);
#if defined(VERSION_US) || defined(VERSION_EU)
    index = (*(unsigned char *)&g_gtos_us_selected_language + 1) * 2;
    arc_unpack_entry(archive, index + 8, (int)g_gtos_localized_course_str_buf, 0);
    arc_unpack_entry(archive, index + 9, (int)g_gtos_loc_strings_buf, 0);
#endif
    if (replay)
        cd_load_file_retry((int)"replay.dat", (int)g_gtos_arcade_archive_buf, 0, 0);
}

extern char g_gtos_root_screen[];

void option_screen_run(void)
{
    printf((int)"option menu.\n");
    root_screen_set_child((int)g_gtos_options_screen);
    menu_first_screen((int)g_gtos_menu_ctx_storage, (int)g_gtos_root_screen);
    shell_load_arcade2_assets(0);
    music_file_init();
    cd_pause(1);
    menu_run();
    cd_pause(1);
}

extern void *g_gtos_replay_theater_screen[7];
extern char g_gtos_launch_replay_flag;

int replay_screen(void)
{
    root_screen_set_child(g_gtos_replay_theater_screen);
    menu_first_screen(g_gtos_menu_ctx_storage, g_gtos_root_screen);
    shell_load_arcade2_assets(1);
    music_file_init();
    cd_pause(1);
    menu_run();
    cd_pause(1);
    if (g_gtos_launch_replay_flag == 1) {
        printf("goto replay\n");
        start_replay();
    }
    return 0;
}
