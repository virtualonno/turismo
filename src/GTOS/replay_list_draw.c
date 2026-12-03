#include "menu_context.h"
#include "player_pad.h"
#include "replay_file.h"
#include "scroll_menu.h"
#include "gtos_internal.h"
/* Replay list: the memory card's replays as a scroll menu, the selected one's
   prompt, the delete-mode prompt and the card usage bar. */

struct MenuLayout {
    signed char scroll_header[2];
    signed char idx[24];
    unsigned char alpha[24];
    short x[24];
    short y[24];
    short pad[3];
};

extern char k_gtos_replay_delete_prompt_negcon[];

int pack_gray_rgb();
int menu_pulse_channel();
int draw_text_kerned();
void scroll_menu_draw();
void replay_item_draw_jp();
void bmp_font_select();
void font_set_code();
void bmp_font_set_color();

void replay_list_draw(int ot, int x, int y, int state, int fade, int replay_op, int show_usage)
{
    struct MenuLayout layout;
    signed char *ip;
#if !defined(VERSION_US) && !defined(VERSION_EU)
    unsigned char *ap;
#endif
    struct MenuLayout *lp;
    int i;
    struct MenuContext *ctx;
    int has_prompt;
    char *prompt;

    prompt = k_gtos_replay_delete_prompt;
    ctx = (struct MenuContext *)g_gtos_active_menu_ctx;
    has_prompt = 0;
    lp = &layout;
    scroll_menu_draw(ot, g_gtos_replay_list_menu_state, x + 160, y + 62, state, fade, 1, lp);
    font_set_code(2);
#if defined(VERSION_US) || defined(VERSION_EU)
    i = 0;
    ip = layout.idx;
#else
    ip = layout.idx;
    ap = layout.alpha;
    i = 0;
#endif
    for (;;) {
        int selected;
        if (*ip < 0)
            break;
        if (*ip == ((struct ScrollMenu *)g_gtos_replay_list_menu_state)->selected) {
            selected = 1;
#if defined(VERSION_US) || defined(VERSION_EU)
            font_set_code(2);
            bmp_font_select(2);
            bmp_font_set_color(pack_gray_rgb(fade >> 1));
#endif
            replay_item_prompt_draw(ot, x + 160, y + 210, *ip, replay_op);
        } else {
            selected = 0;
        }
#if !defined(VERSION_US) && !defined(VERSION_EU)
        replay_item_draw_jp(ot + 4, lp->x[i], lp->y[i], *ap, *ip, selected, replay_op, show_usage);
        ip++;
        ap++;
#else
        replay_item_draw_jp(ot + 4, layout.x[i], layout.y[i], layout.alpha[i], *ip, selected, replay_op, show_usage);
        ip++;
#endif
        i++;
    }
    if ((replay_op == 0) & (g_gtos_replay_delete_chord != 1)) {
        font_set_code(0);
        bmp_font_set_color(pack_gray_rgb(menu_pulse_channel(PULSE_CH_R, fade >> 1)));
        bmp_font_select(1);
        has_prompt = 1;
        if ((ctx->pad_raw[0][1] & 0xf0) == PAD_TYPE_NEGCON) {
            prompt = k_gtos_replay_delete_prompt_negcon;
        }
        draw_text_kerned(ot, x + 24, y + 44, prompt, 0);
    }
    if (show_usage != 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
        replay_usage_bar_draw(ot, x + 160, y + 190, fade, ((struct ScrollMenu *)g_gtos_replay_list_menu_state)->selected, has_prompt);
#else
        replay_usage_bar_draw(ot, x + 160, y + 186, fade, ((struct ScrollMenu *)g_gtos_replay_list_menu_state)->selected, has_prompt);
#endif
    }
}

/* Replay save: sets up the replay header in the card buffer, and the block count the
   player chooses from 2 up to max_blocks. */

void replay_blocks_init(char *buf, int max_blocks)
{
    int i;
    /* local pointer keeps header write addressed off its own base register */
    char **header = &g_gtos_replay_header_ptr;
    short *slot;

    g_gtos_replay_card_buf_ptr = buf;
    *header = buf + 512;
    g_gtos_replay_max_blocks = max_blocks;
    g_gtos_replay_alloc_blocks = 2;
    ((ReplayFileHeader *)buf)->dir.used_blocks = 0;
    buf[512] = 0;
    slot = (short *)(*header + 3336);
    for (i = 0; i < 1024; i++) {
        *slot++ = 1024;
    }
}


int mc_select_replay_blocks(PadState *pad)
{
    signed char *blocks = &g_gtos_replay_alloc_blocks;
    int sel;
    int buttons;
    int n;

    sel = -1;
    buttons = pad->trig | pad->rep;
    n = menu_step_value(buttons, *blocks - 2, g_gtos_replay_max_blocks - 1, 0x80, 0x20, 0, 0) + 2;
    *blocks = n;
    if (buttons & 0x6000) {
        char **hp = &g_gtos_replay_header_ptr;

        (*hp)[1] = n;
        ((ReplayDir *)*hp)->total_blocks = (((unsigned char *)*hp)[1] << 6) - 47;
        sel = *blocks;
    }
    if (buttons & 0x9000) {
        sel = -2;
    }
    return sel;
}
