#include "gt_screen_descriptor.h"
#include "result_menu.h"

/* VS results screen setup: titles the screen for the winner or a draw, formats
   the total time, looks up the car and course names and starts the music. */
#include "gtmain_internal.h"
#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char k_gtmain_str_player1_win[];
extern char k_gtmain_str_player2_win[];
extern char k_gtmain_str_draw[];
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
extern struct GTScreenDescriptor vs_result_screen;
#else
extern struct GTScreenDescriptor vs_result_screen;
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_loc_string_block[];
#endif
void result_start_music(int mode);
char *strip_arcade_course_prefix(char *name);
int car_name_by_index(int car_index);
char *format_race_time(char *buf, unsigned int time_ms);
int course_name_by_index(int course_index);

enum {
    RESULT_MUSIC_VS_BATTLE = 2
};

int vs_result_init(void)
{
    struct GTScreenDescriptor *screen;
#if defined(VERSION_US) || defined(VERSION_EU)
    char *title;
#endif
    int winner;
    struct ResultMenu *menu = &RESULT_MENU;

    __asm__("" : "=r"(screen) : "0"(&vs_result_screen));
#if defined(VERSION_US) || defined(VERSION_EU)
    __asm__("" : "=r"(title) : "0"(g_gtmain_loc_string_block + 0x76a));
    screen->title = title;
    winner = menu->new_record;
    switch (winner) {
    case 0:
        screen->title = title - 0x30;
        break;
    case 1:
        screen->title = title - 0x18;
        break;
    }
#else
    screen->title = k_gtmain_str_draw;
    winner = menu->new_record;
    switch (winner) {
    case 0:
        screen->title = k_gtmain_str_player1_win;
        break;
    case 1:
        screen->title = k_gtmain_str_player2_win;
        break;
    }
#endif
    winner = menu->total;
    format_race_time(menu->total_text, winner);
    menu->car_name = (char *)car_name_by_index(((unsigned short *)menu->total_records)[4]);
    menu->course_name = strip_arcade_course_prefix((char *)course_name_by_index(current_course));
    result_start_music(RESULT_MUSIC_VS_BATTLE);
    return 0;
}
