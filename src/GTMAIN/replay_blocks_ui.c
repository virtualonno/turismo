#include "menu_context.h"
#include "player_pad.h"
#include "race_font.h"
#include "replay_file.h"
#include "gtmain_internal.h"

#if !defined(VERSION_US) && !defined(VERSION_EU)
extern char k_gtos_replay_delete_prompt[];
extern char k_gtos_replay_delete_prompt_negcon[];
#endif
typedef struct {
    short count;
    signed char id[24];
    unsigned char kind[24];
    short x[24];
    short y[24];
} Panel;

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_loc_string_block[];
#endif
void scroll_menu_draw(int ot, void *m, int x, int y, int state, int bright, int record_layout, void *layout);
int menu_gray_color(int level);
int menu_pulse_channel_gtmain(int channel, int scale);
int draw_spaced_text(int ot, int x, int y, int text, int spacing);
void gtmain_replay_usage_bar_draw(unsigned int *ot, int x, int y, int alpha, int index, int saving);
void font_set_face(int font);
void font_set_mode(int mode);
void font_set_tint(unsigned int rgb);

void replay_list_draw(int ot, int x, int y, int state, int fade, int replay_op, int show_size)
{
    Panel layout;
    signed char *idx;
#if !defined(VERSION_US) && !defined(VERSION_EU)
    unsigned char *alpha;
#endif
    Panel *lp;
    int i;
    int pad;
    int show_delete_prompt;
    char *prompt;

#if defined(VERSION_US) || defined(VERSION_EU)
    prompt = g_gtmain_loc_string_block + 0x135c;
#else
    prompt = k_gtos_replay_delete_prompt;
#endif
    pad = g_gtmain_menu_runner_ptr;
    show_delete_prompt = 0;
    lp = &layout;
    scroll_menu_draw((int)ot, g_gtmain_mc_replay_list_menu, x + 160, y + 62, state, fade, 1, lp);
    font_set_mode(2);
#if defined(VERSION_US) || defined(VERSION_EU)
    i = 0;
    idx = layout.id;
#else
    idx = layout.id;
    alpha = layout.kind;
    i = 0;
#endif
    for (;;) {
        int selected;
        if (*idx < 0)
            break;
        if (*idx == g_gtmain_mc_replay_list_menu[1]) {
            selected = 1;
#if defined(VERSION_US) || defined(VERSION_EU)
            font_set_mode(2);
            font_set_face(RACE_FONT_12);
            font_set_tint(menu_gray_color(fade >> 1));
#endif
            mc_replay_action_draw(ot, x + 160, y + 210, *idx, replay_op);
        } else {
            selected = 0;
        }
#if !defined(VERSION_US) && !defined(VERSION_EU)
        mc_replay_entry_draw(ot + 4, lp->x[i], lp->y[i], *alpha, *idx, selected, replay_op, show_size);
        idx++;
        alpha++;
#else
        mc_replay_entry_draw(ot + 4, layout.x[i], layout.y[i], layout.kind[i], *idx, selected, replay_op, show_size);
        idx++;
#endif
        i++;
    }
    if ((replay_op == 0) & (g_gtmain_replay_list_delete_active != 1)) {
        unsigned char *raw_pad;

        font_set_mode(0);
        font_set_tint(menu_gray_color(menu_pulse_channel_gtmain(PULSE_CH_R, fade >> 1)));
        font_set_face(RACE_FONT_8);
        show_delete_prompt = 1;
        raw_pad = ((struct MenuContext *)pad)->pad_raw[0];
        if ((raw_pad[1] & 0xf0) == 0x20) {
#if defined(VERSION_US) || defined(VERSION_EU)
            prompt = g_gtmain_loc_string_block + 0x137b;
#else
            prompt = k_gtos_replay_delete_prompt_negcon;
#endif
        }
        draw_spaced_text(ot, x + 24, y + 44, (int)prompt, 0);
    }
    if (show_size != 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
        gtmain_replay_usage_bar_draw(ot, x + 160, y + 190, fade, g_gtmain_mc_replay_list_menu[1], show_delete_prompt);
#else
        gtmain_replay_usage_bar_draw(ot, x + 160, y + 186, fade, g_gtmain_mc_replay_list_menu[1], show_delete_prompt);
#endif
    }
}
#ifndef VERSION_EU

#endif
#ifdef VERSION_EU

#endif

void mc_init_replay_blocks(char *buf, int max_blocks)
{
    int i;
    char **header = &g_gtmain_mc_replay_header_ptr;
    short *sector_link;
    g_gtmain_mc_replay_buf_ptr = buf;
    *header = buf + 512;
    g_gtmain_replay_folder_max_blocks = max_blocks;
    g_gtmain_replay_folder_blocks = 2;
    ((ReplayFileHeader *)buf)->dir.used_blocks = 0;
    buf[512] = 0;
    sector_link = (short *)(*header + 3336);
    for (i = 0; i < 1024; i++) {
        *sector_link++ = 1024;
    }
}

int mc_select_replay_blocks(PadState *pad)
{
    int result;
    signed char *blocks;
    unsigned short pressed;
    unsigned short repeat;
    int max_blocks;
    int buttons;
    int prev_blocks;
    int next_blocks;

    result = -1;
    blocks = &g_gtmain_replay_folder_blocks;
    pressed = pad->trig;
    repeat = pad->rep;
    max_blocks = g_gtmain_replay_folder_max_blocks;
    buttons = pressed | repeat;
    prev_blocks = *blocks;
    next_blocks = menu_step_cursor(buttons, prev_blocks - 0x2, max_blocks - 0x1, 0x80, 0x20, 0, 0) + 2;
    *blocks = next_blocks;
    if ((buttons & 0x6000) != 0) {
        char **header = &g_gtmain_mc_replay_header_ptr;

        (*header)[1] = next_blocks;
        ((ReplayDir *)*header)->total_blocks = (((unsigned char *)*header)[1] << 6) - 47;
        result = *blocks;
    }
    if ((buttons & 0x9000) != 0) {
        result = -2;
    }
    return result;
}
