/* The setting save list on the memory-card screen: the count of free files,
   the delete-mode prompt and one row per setting file. */
#include "menu_context.h"
#include "menu_pulse.h"
#include "setting.h"
#include "scroll_menu.h"
#include "gt_crt.h"

#ifdef VERSION_US
#define g_gtmain_mc_setting_list_menu g_gtmain_mc_setting_list_menu
#define g_gtos_setting_new_slot_idx g_gtos_setting_new_slot_idx_us
#define g_gtos_setting_menu_entries g_gtos_setting_list_entries_us
#define g_gtos_setting_entry_flags g_gtos_setting_compat_flags_us
#define g_gtos_setting_ui_flags g_gtos_setting_list_ops_us
#define g_gtos_setting_delete_mode g_gtos_setting_delete_mode_us
#elif defined(VERSION_EU)
#define g_gtmain_mc_setting_list_menu g_gtmain_mc_setting_list_menu
#define g_gtos_setting_new_slot_idx g_gtos_setting_new_slot_idx_eu
#define g_gtos_setting_menu_entries g_gtos_setting_list_entries_eu
#define g_gtos_setting_entry_flags g_gtos_setting_compat_flags_eu
#define g_gtos_setting_ui_flags g_gtos_setting_list_ops_eu
#define g_gtos_setting_delete_mode g_gtos_setting_delete_mode_eu
#endif

extern char k_gtmain_mc_files_free_fmt[];
extern char k_gtos_replay_delete_prompt[];
#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char k_gtos_replay_delete_prompt_negcon[];
#endif
extern struct ScrollMenu g_gtmain_mc_setting_list_menu;
extern unsigned short g_gtos_setting_new_slot_idx;
extern struct ScrollMenuItem *g_gtos_setting_menu_entries;
extern signed char *g_gtos_setting_entry_flags;
extern char g_gtos_setting_ui_flags[3];
extern char g_gtos_setting_delete_mode;
extern struct MenuContext *g_gtos_active_menu_ctx;

int menu_palette_color(int index, int level);
int menu_gray_color(int gray);
int menu_pulse_channel(int channel, int scale);
int draw_spaced_text(int ot, int x, int y, int text, int spacing);
void setting_list_draw_status(int ot, int x, int y, int status);
void setting_list_draw_row(int ot, int x, int y, int brightness, int slot, int dim, int highlight, int alternate);
void font_set_face(int font);
void font_set_mode(int code);
void font_set_tint(unsigned int rgb);
int font_string_width(int font, char *s);
int font_print_string(int ot, int x, int y, int str);
void scroll_menu_draw(int ot, struct ScrollMenu *m, int x, int y, int state, int bright, int record_layout, ScrollMenuLayout *layout);

void setting_save_list_draw_us(struct SettingData *file, int ot, int x, int y, int state, int bright)
{
    ScrollMenuLayout layout;
    char text[128];
    ScrollMenuLayout *rows;
    unsigned char *alpha;
    char *prompt;
    int count = 0;
    int i;
    int half_bright;
    int width;
    struct SettingEntry *entries;

    prompt = k_gtos_replay_delete_prompt;
    if ((((struct MenuContext *)g_gtos_active_menu_ctx)->pad_raw[0][1] & 0xf0) == PAD_TYPE_NEGCON) {
#if defined(VERSION_US) || defined(VERSION_EU)
        prompt += 31;
#else
        prompt = k_gtos_replay_delete_prompt_negcon;
#endif
    }

    entries = file->entries;
    for (i = 0; i < SETTING_SLOTS; i++) {
        if (entries[i].used != 0) {
            count++;
        }
    }

    crt_sprintf_gtos_alias(text, k_gtmain_mc_files_free_fmt, SETTING_SLOTS - count, SETTING_SLOTS);
    font_set_mode(0);
    half_bright = bright >> 1;
    font_set_tint(menu_palette_color(6, half_bright));
    font_set_face(1);
    width = font_string_width(1, text);
    font_print_string(ot, x + 304 - width, y + 180, text);

    if (g_gtos_setting_delete_mode != 1) {
        font_set_tint(menu_gray_color(menu_pulse_channel(PULSE_CH_R, half_bright)));
        draw_spaced_text(ot, x + 24, y + 41, prompt, 0);
    }

    rows = &layout; /* local pointer keeps &layout in a register ahead of scroll_menu_draw */
    scroll_menu_draw(ot, &g_gtmain_mc_setting_list_menu, x + 160, y + 59, state, bright, 1, rows);
    font_set_mode(2);

    alpha = layout.alpha;
    for (i = 0; ; i++) {
        int item = layout.idx[i];
        int selected;
        if (item < 0) {
            break;
        }
        selected = 0;
        if (item == g_gtmain_mc_setting_list_menu.selected) {
            selected = 1;
#if defined(VERSION_US) || defined(VERSION_EU)
            font_set_mode(2);
            font_set_face(2);
            font_set_tint(menu_gray_color(bright >> 1));
            setting_list_draw_status(ot, x + 160, y + 192, g_gtos_setting_entry_flags[layout.idx[i]]);
#else
            setting_list_draw_status(ot, x + 160, y + 192, g_gtos_setting_entry_flags[item]);
#endif
        }
        if ((item == g_gtos_setting_new_slot_idx) & (g_gtos_setting_ui_flags[0] == 1)) {
            int brightness = alpha[i];
            if (g_gtos_setting_delete_mode != 0) {
                brightness >>= 1;
            }
            setting_list_draw_row(ot, rows->x[i], rows->y[i], brightness, -1, 1, selected, 1);
        } else {
            setting_list_draw_row(ot, rows->x[i], rows->y[i], alpha[i], (int)g_gtos_setting_menu_entries[layout.idx[i]].data, g_gtos_setting_entry_flags[layout.idx[i]], selected, 1);
        }
    }
}
