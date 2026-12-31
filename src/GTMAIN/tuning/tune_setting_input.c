/* Tune setting screen input: confirming the setting applies it to the car. */
#include "../tune_setting.h"
#include "../gtmain_internal.h"

int tune_setting_input(void)
{
    char *input = g_gtmain_menu_runner_ptr;
    int result, status;

    menu_bgm_poll();
    result = 0;
    if (*input != 0) {
        menu_set_fade_speed(1);
        status = setting_slider_input((int)&tune_setting_selection, input + 2);
        if (status != -2) {
            /* range guard preserves GCC 2.7.2 branch sequence for status == -3 */
            if (status < -1 && status == -3) {
                menu_play_sfx(MENU_SFX_SELECT);
                result = 1;
                tune_setting_write(tune_viewport_cursor.cursor, *(char *)&g_gtmain_tune_setup_tab_index);
            }
        } else {
            menu_play_sfx(MENU_SFX_BACK);
            result = 1;
        }
    }
    return result;
}
