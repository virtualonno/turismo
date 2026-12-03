#include "menu_command.h"
#include "menu_list.h"
#include "gtos_internal.h"

extern unsigned char g_gtos_course_movie_ids_normal_west[];
extern struct MenuList g_gtos_course_list_normal_west;
extern unsigned char g_gtos_course_movie_ids_hifi_west[];
extern struct MenuList g_gtos_course_list_hifi_west;
extern struct GTScreenDescriptor g_gtos_exit_screen;
extern int g_gtos_menu_cmd_course;
void arcade_midi_stop(void);
void course_movie_select(int clip_id);
#ifdef VERSION_US
void movie_tick_us();
#else
void course_movie_update();
#endif
void course_movie_pause(void);
void course_movie_stop(void);
void menu_play_sfx(int index);
void course_load_preview_tim(int entry);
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

    mode = *(char *)&g_gtos_main_menu_dest_id;
    list = (struct MenuList *)&g_gtos_course_list_normal_west;
#if defined(VERSION_US) || defined(VERSION_EU)
    tim_base = 36;
#else
    tim_base = 35;
#endif
    movie_ids = (unsigned char *)g_gtos_course_movie_ids_normal_west;
    result = 0;
    ctx = (char *)g_gtos_active_menu_ctx;
    if (mode == 6) {
        list = (struct MenuList *)&g_gtos_course_list_hifi_west;
#if defined(VERSION_US) || defined(VERSION_EU)
        tim_base = 44;
#else
        tim_base = 43;
#endif
        movie_ids = (unsigned char *)g_gtos_course_movie_ids_hifi_west;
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
        case MENU_LIST_RESULT_CANCEL:
            result = 1;
            course_movie_pause();
            course_movie_stop();
            menu_play_sfx(2);
            break;
        case MENU_LIST_RESULT_MOVED:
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
            menu_stack_push(&g_gtos_exit_screen);
            arcade_midi_stop();
            break;
        case MENU_LIST_RESULT_NONE:
            break;
        }
    }
    return result;
}
