/* Enter handler for the Course Selection screen. */
#include "arcade_unlock.h"
#include "menu_list.h"
#include "region.h"

extern unsigned char g_gtos_course_movie_ids_normal_west[];
extern char g_gtos_course_unlock_flags_west[];
extern struct MenuList g_gtos_course_list_normal_west;
extern unsigned char g_gtos_course_movie_ids_hifi_west[];
extern struct MenuList g_gtos_course_list_hifi_west;
extern signed char g_gtos_main_menu_dest_id;
void course_movie_init(void);
void course_movie_select(int clip_id);
void course_load_preview_tim(int entry);
void menu_list_reset(struct MenuList *list);

int course_select_enter(void)
{
    int idx;
    unsigned char *flags;
    int movie;

    idx = 4;
    flags = (unsigned char *)g_gtos_course_unlock_flags_west;
    do {
        if (arcade_entry_unlocked(idx) != 0) {
            *flags &= 0x3f;
        } else {
            *flags |= 0x40;
        }
        ++idx;
        flags += 0xc;
    } while (idx < 8);
    course_movie_init();
    if (*(char *)&g_gtos_main_menu_dest_id == 6) {
        menu_list_reset(&g_gtos_course_list_hifi_west);
        course_load_preview_tim(COURSE_PREVIEW_TIM_HIFI);
        movie = g_gtos_course_movie_ids_hifi_west[0];
    } else {
        menu_list_reset(&g_gtos_course_list_normal_west);
        course_load_preview_tim(COURSE_PREVIEW_TIM_NORMAL);
        movie = g_gtos_course_movie_ids_normal_west[0];
    }
    course_movie_select(movie);
    return 0;
}
