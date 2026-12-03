#include "scroll_menu.h"
#include "gtos_internal.h"

typedef struct PadProfile PadProfile;
int menu_palette_color(int index, int level);
int draw_text_kerned(int ot, int x, int y, int text, int spacing);
int font_text_width_spaced(int font, char *str, int spacing);
void scroll_menu_draw(void *ot, void *m, int x, int y, int state, int bright, int record_layout, void *layout);
void pad_config_draw_column(int ot, int col_x, int screen_y, int brightness, short *row_y, PadProfile *profile, int slot, int selected_row, int unused_edge_x, int edit_focus);
void negcon_calib_draw(int screen, int x, int y, int brightness, int choice, PadProfile *profile, int slot, int mode);
void bmp_font_select(int font);
void bmp_font_set_color(unsigned int rgb);

#if defined(VERSION_US)
extern int g_gtos_opt_subpage_edit_mode_us;
extern char *g_gtos_opt_page_menus_us[];
extern char g_gtos_opt_analog_1p_cursor_us, g_gtos_opt_analog_2p_cursor_us, g_gtos_opt_ctrl_2p_cursor_us;
extern unsigned char g_gtos_us_ctrl_profiles_buf[];
extern char g_gtos_us_dpad_assign_hint[];
void option_draw_general_page(int screen, int x, int y, int brightness, short *layout, int selected);
int option_draw_view_page_west(int screen, int x, int unused, int brightness, short *layout, int selected);
#define draw_first option_draw_general_page
#define draw_second option_draw_view_page_west
#define mode_flag (*(char *)&g_gtos_opt_subpage_edit_mode_us)
#define choices g_gtos_opt_page_menus_us
#define first_choice g_gtos_opt_analog_1p_cursor_us
#define second_choice g_gtos_opt_analog_2p_cursor_us
#define default_choice g_gtos_opt_ctrl_2p_cursor_us
#define descriptions g_gtos_us_ctrl_profiles_buf
#define player_labels (g_gtos_us_dpad_assign_hint + 65)
#elif defined(VERSION_EU)
extern char g_gtos_opt_subpage_edit_mode_eu;
extern char *g_gtos_opt_page_menus_eu[];
extern char g_gtos_opt_analog_1p_cursor_eu, g_gtos_opt_analog_2p_cursor_eu, g_gtos_opt_ctrl_2p_cursor_eu;
extern unsigned char g_gtos_eu_ctrl_profiles_buf[];
extern char g_gtos_eu_dpad_assign_hint[];
struct LanguageOption {
    int id;
    char *label;
};
extern struct ScrollMenu g_gtos_opt_bgm_menu_eu;
int pack_gray_rgb(int gray);
int menu_pulse_channel(int channel, int scale);
enum {
    OPTION_PAGE_PULSE_LANGUAGE = 3
};
void option_draw_general_page(int screen, int x, int y, int brightness, short *layout, int selected);
int option_draw_view_page_west(int screen, int x, int unused, int brightness, short *layout, int selected);
#define draw_first option_draw_general_page
#define draw_second option_draw_view_page_west
#define mode_flag g_gtos_opt_subpage_edit_mode_eu
#define choices g_gtos_opt_page_menus_eu
#define first_choice g_gtos_opt_analog_1p_cursor_eu
#define second_choice g_gtos_opt_analog_2p_cursor_eu
#define default_choice g_gtos_opt_ctrl_2p_cursor_eu
#define descriptions g_gtos_eu_ctrl_profiles_buf
#define player_labels (g_gtos_eu_dpad_assign_hint + 65)
#else
extern signed char g_gtos_option_subpage_active;
extern struct ScrollMenu *g_gtos_opt_page_menus[];
extern char g_gtos_opt_analog_1p_cursor_jp, g_gtos_opt_analog_2p_cursor_jp, g_gtos_opt_ctrl_cfg_2p_cursor_jp;
extern unsigned char g_gtos_pad_cfg_profiles[];
extern char k_gtos_jp_opt_dpad_assign_hint[], k_gtos_jp_opt_player1_label[], k_gtos_jp_opt_player2_label[];
void option_draw_general_page(int screen, int x, int y, int brightness, short *layout);
int option_draw_view_page(int screen, int x, int unused, int brightness, short *layout);
#define draw_first option_draw_general_page
#define draw_second option_draw_view_page
#define mode_flag (*(char *)&g_gtos_option_subpage_active)
#define choices g_gtos_opt_page_menus
#define first_choice g_gtos_opt_analog_1p_cursor_jp
#define second_choice g_gtos_opt_analog_2p_cursor_jp
#define default_choice g_gtos_opt_ctrl_cfg_2p_cursor_jp
#define descriptions g_gtos_pad_cfg_profiles
#endif

void option_draw_page(int mode, int screen, int x, int y, int state, int brightness)
{
    char *choice;
    short layout[76];

    switch (mode) {
#ifdef VERSION_EU
    case 5:
        {
            int i, width;

            draw_pad_config_title(mode, screen, x, y, brightness);
            bmp_font_select(1);
            width = 0;
            for (i = 0; i < 10; i++) {
                i = font_text_width_spaced(1, ((struct LanguageOption *)g_gtos_opt_bgm_menu_eu.items)[i].label, 0);
                if (width < i)
                    width = i;
            }
            for (i = 0; i < 10; i++) {
                bmp_font_set_color(pack_gray_rgb(brightness >> 1));
                if (i == g_gtos_opt_bgm_menu_eu.selected)
                    bmp_font_set_color(pack_gray_rgb(menu_pulse_channel(OPTION_PAGE_PULSE_LANGUAGE, brightness >> 1)));
                draw_text_kerned(screen, x - (width >> 1), y + 94 + i * 12, ((struct LanguageOption *)g_gtos_opt_bgm_menu_eu.items)[i].label, 0);
            }
        }
        break;
#endif
    case 3:
        draw_pad_config_title(mode, screen, x, y, brightness);
        negcon_calib_draw(screen, x, y + 64, brightness, first_choice, descriptions, 0, mode_flag);
        break;
    case 4:
        draw_pad_config_title(mode, screen, x, y, brightness);
        negcon_calib_draw(screen, x, y + 64, brightness, second_choice, descriptions + 41, 1, mode_flag);
        break;
    case 0:
    case 1:
    case 2:
        choice = (char *)choices[mode];
        draw_pad_config_title(mode, screen, x, y, brightness);
        switch (mode) {
        case 0:
            scroll_menu_draw(screen + 4, choice, x - 130, y + 94, state, brightness, 1, layout);
#if defined(VERSION_US) || defined(VERSION_EU)
            draw_first(screen, x, y, brightness, layout, choice[1]);
#else
            draw_first(screen, x, y, brightness, layout);
#endif
            break;
        case 1:
            scroll_menu_draw(screen + 4, choice, x - 130, y + 94, state, brightness, mode, layout);
#if defined(VERSION_US) || defined(VERSION_EU)
            draw_second(screen, x, y, brightness, layout, choice[1]);
#else
            draw_second(screen, x, y, brightness, layout);
#endif
            break;
        case 2:
        default:
            bmp_font_select(2);
            bmp_font_set_color(menu_palette_color(7, brightness >> 1));
#if defined(VERSION_US) || defined(VERSION_EU)
            draw_text_kerned(screen, x - 140, y + 208, player_labels, 0);
            {
                int offset = font_text_width_spaced(2, player_labels + 5, 0) - 140;
                draw_text_kerned(screen, x - offset, y + 208, player_labels + 5, 0);
            }
#else
            draw_text_kerned(screen, x - 140, y + 208, k_gtos_jp_opt_player1_label, 0);
            {
                int offset = font_text_width_spaced(2, k_gtos_jp_opt_player2_label, 0) - 140;
                draw_text_kerned(screen, x - offset, y + 208, k_gtos_jp_opt_player2_label, 0);
            }
#endif
            bmp_font_select(1);
            if (mode_flag == 1) {
                bmp_font_set_color(menu_palette_color(2, brightness >> 1));
#if defined(VERSION_US) || defined(VERSION_EU)
                draw_text_kerned(screen, x - (font_text_width_spaced(1, player_labels - 65, 0) >> 1), y + 44, player_labels - 65, 0);
#else
                draw_text_kerned(screen, x - (font_text_width_spaced(1, k_gtos_jp_opt_dpad_assign_hint, 0) >> 1), y + 44, k_gtos_jp_opt_dpad_assign_hint, 0);
#endif
            }
            scroll_menu_draw(screen + 4, choice, x, y + 45, state, brightness, 1, layout);
#if defined(VERSION_US) || defined(VERSION_EU)
            pad_config_draw_column(screen, x - 102, y, brightness, layout, descriptions, 0, choice[1], x - 128, mode_flag);
            pad_config_draw_column(screen, x + 86, y, brightness, layout, descriptions + 41, 1, default_choice, x + 128, mode_flag);
#else
            pad_config_draw_column(screen, x - 94, y, brightness, layout, descriptions, 0, choice[1], x - 128, mode_flag);
            pad_config_draw_column(screen, x + 78, y, brightness, layout, descriptions + 41, 1, default_choice, x + 128, mode_flag);
#endif
            break;
        }
        break;
    }
}
