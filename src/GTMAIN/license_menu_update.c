/* License test menu shown after a test: retry, replay, records and session choice. */
#include "menu_scroll.h"
#include "menu_input.h"
#include "car_preview.h"
#include "gt_screen_descriptor.h"
#include "gtmain_internal.h"

/* The license menu's view of g_gtmain_quick_menu_state. */
struct LicenseMenuState {
    char header_padding[8];
    signed char result;
    char status_padding[2];
    signed char session;
    signed char session_count;
};

extern struct ScrollMenu g_gtmain_license_session_menu;
extern char g_gtmain_quick_menu_state[];
extern struct GTScreenDescriptor g_gtmain_license_records_screen;
extern struct GTScreenDescriptor memcard_screen;
void license_menu_car_preview(int ot, int x, int y);

asm("\t.extern\tg_gtmain_license_records_screen, 28\n");

void license_menu_car_preview(int ot, int x, int y)
{
    menu_bgm_poll();
    draw_car_preview(ot, x + 0xa0, y + 0x88, -512, 0x208, 0, 2, 1);
}

/* The active series/round pair holds the class and test during a license. */
struct LicenseSelection {
    unsigned char class_id;
    unsigned char test;
};

static inline unsigned char *selected_test(unsigned char *base)
{
    struct LicenseSelection *selection = (struct LicenseSelection *)base;
    return &selection->test;
}

int license_menu_update(void)
{
    struct InputState *input = (struct InputState *)g_gtmain_menu_runner_ptr;
    struct LicenseMenuState *st;
    int ret = 0;
    int choice;
    unsigned short buttons;

    menu_bgm_poll();
    st = (struct LicenseMenuState *)g_gtmain_quick_menu_state;
    if (input->active != 0) {
        kanji_enable();
        choice = scroll_menu_input(&g_gtmain_license_session_menu, &input->edge_mask);
        switch (choice) {
        case SCROLL_MENU_CANCEL:
            menu_play_sfx(MENU_SFX_BACK);
            goto cancel;
        case 5:
            menu_play_sfx(MENU_SFX_SELECT);
        cancel:
            st->result = -1;
            menu_stack_push(&g_gtmain_menu_exit_screen_desc);
            ret = 3;
            break;
        case SCROLL_MENU_NONE:
            if (g_gtmain_license_session_menu.selected == 2) {
                buttons = input->pressed | input->repeated;
                if (buttons & 0x80) {
                    menu_play_sfx(MENU_SFX_CURSOR);
                    if (--st->session < 0)
                        st->session = st->session_count - 1;
                } else if (buttons & 0x20) {
                    menu_play_sfx(MENU_SFX_CURSOR);
                    if (++st->session >= st->session_count)
                        st->session = 0;
                }
            }
            break;
        case 3:
            menu_play_sfx(MENU_SFX_SELECT);
            mc_prepare_current_replay_save(menu_bgm_poll, license_menu_car_preview);
            menu_stack_push(&memcard_screen);
            ret = 3;
            break;
        case 4:
            menu_play_sfx(MENU_SFX_SELECT);
            menu_stack_push(&g_gtmain_license_records_screen);
            ret = 3;
            break;
        default:
            menu_play_sfx(MENU_SFX_SELECT);
            st->result = choice;
            if (choice == 2) {
                unsigned char *active = &g_gtmain_active_series_or_license_class;

                if (*selected_test(active) == st->session)
                    st->result = 1;
                *selected_test(active) = st->session;
            }
            menu_stack_push(&g_gtmain_menu_exit_screen_desc);
            ret = 3;
            break;
        }
    }
    return ret;
}
