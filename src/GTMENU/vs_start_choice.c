#include "vs_screen.h"
#include "gtmenu_internal.h"
/* The VS screen's START/EXIT choice under player 1's panel (Japan). */
#if !defined(VERSION_US) && !defined(VERSION_EU)
#include "menu_box.h"
#include "vs_screen.h"

extern const char g_exit_str[];
extern int g_gtmenu_vs_start_exit_boxes_jp[];
extern struct MenuBox g_gtmenu_vs_exit_box_jp[];
void draw_choice_pair(int unused, int selected, int ot, int box1, int box2, int label1, int label2, int pulse_tick);

void draw_start_choice(VsState *vs, int player, int ot)
{
    if (player == 0) {
        draw_choice_pair(vs, vs->button[0], ot, g_gtmenu_vs_start_exit_boxes_jp, g_gtmenu_vs_exit_box_jp,
                      "START", g_exit_str, vs->frame);
    }
}
#endif

/* The VS screen's AT/MT choice for one player (Japan; the Western builds' is transmission_choice.c). */

/* One box per player: x0, y0, x1, y1. */
static short at_boxes[8] = { 273, 237, 353, 253, 273, 422, 353, 438 };
static short mt_boxes[8] = { 353, 237, 433, 253, 353, 422, 433, 438 };

void draw_transmission_choice(VsState *vs, int player, int ot, int steady)
{
    draw_choice_pair(vs, vs->transmission[player], ot, &at_boxes[player * 4], &mt_boxes[player * 4], "AT", "MT", steady ? 0 : vs->frame);
}
asm("\t.rdata\n\t.align\t2\n\t.word\t0\n\t.text\n");
