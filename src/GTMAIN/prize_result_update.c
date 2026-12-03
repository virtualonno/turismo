#include "machine_get.h"
#include "gtmain_internal.h"

extern struct GTScreenDescriptor g_gtmain_championship_congrats_screen;
extern char g_gtmain_menu_exit_screen_desc[];
extern char g_gtmain_menu_work_area[];


#define MENU (*(struct ResultState *)g_gtmain_menu_work_area)

asm("\t.extern\tg_gtmain_championship_congrats_screen, 28\n\t.extern\tg_gtmain_menu_work_area, 126976\n");

int prize_result_update(void)
{
    struct PadInput *pad = (struct PadInput *)g_gtmain_menu_runner_ptr;
    struct ResultState *menu;
    int result = 0;
    int step = 1;
    unsigned char flags;
    char *text;

    menu_bgm_poll();
    menu = &MENU;
    if (pad->valid) {
        switch (MENU.phase) {
        case 130:
            MENU.before -= MENU.rate;
            if (MENU.before < 0) {
                MENU.before = 0;
                MENU.phase++;
                menu_play_sfx_gtmain(33);
            } else {
                menu_play_sfx_gtmain((MENU.lang & 1) + 31);
                MENU.frames++;
                if (pad->held & 0x6000) {
                    step = 50;
                }
                if (MENU.frames >= 11) {
                    MENU.frames = 0;
                    MENU.rate += step;
                }
                if (pad->pressed & 0x9000) {
                    MENU.before = MENU.rate - 1;
                }
            }
            break;
        case 54:
        case 66:
        case 78:
        case 90:
            menu_play_sfx_gtmain(1);
            menu->phase++;
            break;
        case 170:
            if (pad->pressed & 0xff0f) {
                flags = menu->flags;
                if (flags & 1) {
                    text = (char *)&g_gtmain_championship_congrats_screen;
                } else if (flags & 2) {
                    machine_get_setup((MachineGetState *)menu->text, 0, (struct GTScreenDescriptor *)g_gtmain_menu_exit_screen_desc, 17, 0);
                    text = (char *)&machine_get_screen;
                } else {
                    text = g_gtmain_menu_exit_screen_desc;
                }
                result = 3;
                menu_stack_push(text);
                menu_play_sfx_gtmain(4);
            }
            break;
        default:
            menu->phase++;
            break;
        }
    }
    menu->lang++;
    if (menu->lang >= 4) {
        menu->lang = 0;
    }
    return result;
}
