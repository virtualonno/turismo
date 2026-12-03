#include "menu_command.h"
#include "menu_list.h"
#include "gtos_internal.h"

extern char g_gtos_course_movie_ids_normal_jp[];
extern char g_gtos_course_list_normal_jp[];
extern char g_gtos_course_movie_ids_hifi_jp[];
extern char g_gtos_course_list_hifi_jp[];
extern char g_gtos_exit_screen[];
extern int g_gtos_menu_cmd_course;
void arcade_midi_stop();
void course_movie_select();
#ifdef VERSION_US
void movie_tick_us();
#else
void course_movie_update();
#endif
void course_movie_pause();
void course_movie_stop();
int menu_push_screen();
void menu_play_sfx(int);
void course_load_preview_tim();
struct MenuInput;
int menu_list_update(struct MenuList *list, struct MenuInput *input);

int course_select_update(void)
{
    int mode;
    struct MenuList *list;
    int tim_base;
    unsigned char *movie_ids;
    int result;
    char *ctx;
    char active;
    int choice;
    int selected;
    unsigned char *movie_ptr;

    mode = *(char *)&g_gtos_menu_cmd_mode;
    list = (struct MenuList *)g_gtos_course_list_normal_jp;
#if defined(VERSION_US) || defined(VERSION_EU)
    tim_base = 36;
#else
    tim_base = 35;
#endif
    movie_ids = (unsigned char *)g_gtos_course_movie_ids_normal_jp;
    result = 0;
    ctx = (char *)g_gtos_active_menu_ctx;
    if (mode == 6) {
        list = (struct MenuList *)g_gtos_course_list_hifi_jp;
#if defined(VERSION_US) || defined(VERSION_EU)
        tim_base = 44;
#else
        tim_base = 43;
#endif
        movie_ids = (unsigned char *)g_gtos_course_movie_ids_hifi_jp;
    }
#ifdef VERSION_US
    movie_tick_us();
#else
    course_movie_update();
#endif
    active = *ctx;
    if (active != 0) {
        choice = menu_list_update(list, (struct MenuInput *)(ctx + 2));
        switch (choice) {
        case -2:
            result = 1;
            course_movie_pause();
            course_movie_stop();
            menu_play_sfx(2);
            break;
        case -3:
            selected = list->selected;
            course_load_preview_tim(tim_base + selected);
            movie_ptr = movie_ids + selected;
            course_movie_pause();
            course_movie_select(*movie_ptr);
            break;
        default:
            result = 3;
            course_movie_pause();
            course_movie_stop();
            menu_play_sfx(4);
            *(char *)&g_gtos_menu_cmd_course = choice;
            g_gtos_menu_cmd.command = 1;
            menu_push_screen((int)g_gtos_exit_screen);
            arcade_midi_stop();
            break;
        case -1:
            break;
        }
    }
    return result;
}
