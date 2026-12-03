#include "menu_context.h"
#include "player_pad.h"
#include "scroll_menu.h"
#include "gtmain_internal.h"
#include "race_font.h"

extern char k_gtmain_jp_hint_switch_to_parts[];
extern char k_gtmain_btn_label_l[];
extern int k_gtos_front_icon0_tpage;
extern int k_gtos_front_icon8_uv;
extern int k_gtos_front_icon9_wh;
struct TuneCursorHeader;
int menu_palette_color(int index, int level);
int menu_gray_color(int level);
int draw_spaced_text(int ot, int x, int y, int text, int spacing);
void tune_help_text_draw(int ot, int text, int x, int y, int shade);
struct TuneIconScrollMenu;
struct SetupPageMenu;
void tune_icon_menu_draw(int ot, struct TuneIconScrollMenu *menu, int center_x, int top_y, int screen_state, int intensity, int focused);
void setup_page_draw(int layer, struct SetupPageMenu *menu, int x, int y, int fb_y, int alpha, int flags);
int car_name_by_index(int car_index);
void font_set_face(int font);
void font_set_mode(int mode);
void font_set_tint(unsigned int rgb);
void *add_tpage_prim(unsigned int *ot, unsigned short tpage);
void *add_sprite_prim(unsigned int *ot, unsigned int xy0, unsigned int uv0, unsigned int wh, unsigned int rgb0);

extern char tune_part_summary_screen[];
extern char k_gtmain_str_setup_hdr[];

int tune_part_summary_draw_jp(int ot, int x, int y, int fb_y, int shade)
{
    int input;
    int half;
    int title_color;
    int label_id;
    int label;
    int gray;
    int selection;
    char *entry;
    int hint_color;
    int list_color;
    PadPacket *pad;
    int prompt;
    int blink;
    int hint_ot;
    int hint_y;
    int list_y;
    int state;
    int picking;
    int group;
    int in_page;

    input = g_gtmain_menu_runner_ptr;
    font_set_face(RACE_FONT_8);
    font_set_mode(0);
    half = shade >> 1;
    title_color = menu_palette_color(7, half);
    font_set_tint(title_color);
    label_id = *(short *)&g_gtmain_player_car_ids;
    label = car_name_by_index(label_id);
    draw_spaced_text(ot, x + 0x18, y + 0x28, label, 0);
    gray = half & 0xff;
    entry = (char *)&g_gtmain_change_parts_group_cursor + 13;
    selection = *entry;
    hint_color = gray | gray << 8 | gray << 0x10 | 0x1000000;
    list_color = menu_gray_color(half);
    font_set_tint(list_color);
    font_set_face(RACE_FONT_12);
    font_set_mode(2);
    pad = (PadPacket *)((struct MenuContext *)input)->pad_raw[0];
    prompt = (int)tune_part_summary_screen;
    if ((pad->type & 0xf0) == PAD_TYPE_NEGCON) {
        prompt = (int)k_gtmain_btn_label_l;
    }
    blink = blink_on;
    if (blink != 0) {
        hint_ot = ot - 0x18;
        add_sprite_prim(hint_ot, ((x + 0xde) & 0xffff) | ((hint_y = y + 0x14) << 0x10), k_gtos_front_icon8_uv, k_gtos_front_icon9_wh, hint_color);
        add_tpage_prim(hint_ot, ((*(unsigned char *)&k_gtos_front_icon0_tpage | 0x20) << 0x18 >> 0x18 | 0x200) & 0xffff);
        draw_spaced_text(hint_ot, x + 0xe6, hint_y, prompt, 0);
    }
    draw_spaced_text(ot - 0x18, x + 0xfe, y + 0x14, (int)k_gtmain_str_setup_hdr, 0);
    list_y = y + 0x38;
    state = (int)(char *)&g_gtmain_tune_submenu_state;
    picking = *(char *)state;
    tune_icon_menu_draw(ot, (int)(entry - 13), x + 0x20, list_y, fb_y, shade, (unsigned char)(picking == 0));
    group = tune_group_menu(selection);
    in_page = *(char *)state;
    setup_page_draw(ot, group, x + 0x40, list_y, fb_y, shade, in_page);
    if (*(char *)state != 0) {
        tune_help_text_draw(ot, ((int **)k_gtmain_tune_group_help_tables)[selection][((struct ScrollMenu *)group)->selected], x, y, shade);
    } else {
        tune_help_text_draw(ot, (int)k_gtmain_jp_hint_switch_to_parts, x, y, shade);
    }
    return 0;
}
