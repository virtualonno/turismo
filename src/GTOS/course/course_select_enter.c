/* Enter handler for the Course Selection screen. */
#include "../gtos_internal.h"
#include "race/race_decls.h"
#include "../menu_list.h"
#include "region.h"
#include "movie/movie.h"
#include "../carcade.h"

extern struct ArcadeDualMenuItem g_gtos_course_list_normal_items[8];

int course_select_enter(void)
{
    int idx;
    unsigned char *flags;
    int movie;

    idx = 4;
    flags = (unsigned char *)&g_gtos_course_list_normal_items[4];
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
