#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "gtmenu_internal.h"
#include "player_pad.h"
#include "gt_crt.h"

void reset_pad_state(PadState *pad);

extern unsigned short g_gtmenu_input_viewport_dims[][2];
extern char g_gtmenu_input_repeat_cfg[];
extern short g_gtmenu_pointer_x, g_gtmenu_pointer_y;
extern short g_gtmenu_pointer_min_x, g_gtmenu_pointer_min_y, g_gtmenu_pointer_max_x, g_gtmenu_pointer_max_y;

void init_input(void)
{
    RECT r;
    unsigned short w, h, x, y;

    reset_pad_state((char *)get_pad_state(0));
    reset_pad_state((char *)get_pad_state(1));
    mouse_state_init((struct MouseState *)g_gtmenu_input_repeat_cfg);
    g_gtmenu_pointer_x = 320;
    r.x = r.y = 0;
    g_gtmenu_pointer_y = 154;
    r.w = g_gtmenu_input_viewport_dims[12][0] - 32;
    /* volatile halfword reads prevent CSE across clip-rect writes */
    w = *(volatile unsigned short *)&r.w;
    r.h = g_gtmenu_input_viewport_dims[12][1] - 32;
    h = *(volatile unsigned short *)&r.h;
    ((RECT *)g_gtmenu_cursor_clip_rects)[0] = r;
    r.w = g_gtmenu_input_viewport_dims[0][0];
    x = (unsigned short)r.x;
    r.h = g_gtmenu_input_viewport_dims[0][1];
    y = (unsigned short)r.y;
    ((RECT *)g_gtmenu_cursor_clip_rects)[1] = r;
    g_gtmenu_pointer_min_x = x;
    g_gtmenu_pointer_min_y = y;
    g_gtmenu_pointer_max_x = x + w - 1;
    g_gtmenu_pointer_max_y = y + h - 1;
}

/* Page image cache: record an image's name and VRAM position (x | y << 16) in a slot of the
   32-slot table; a slot is 68 bytes, the name's 64 then the position at the vram label. */

void cursor_history_set(int slot, int name, int x, int y)
{
    int offset;

    offset = slot * 68;
    crt_strcpy(offset + (int)g_gtmenu_page_img_cache_names, name);
    *(int *)((int)&g_gtmenu_page_img_cache_vram + offset) = x | y << 16;
}

/* Page image cache: the slot holding the image called name, its VRAM position stored through pos;
   -1 when no slot holds it. */

static int cursor_history_find(int *pos, int name)
{
    int found;
    int slot;
    int offset;

    found = -1;
    slot = 0;
    /* explicit loop-break header preserves GCC 2.7.2 slot loop branch layout */
    for (;;) {
        if (slot < 32) {
            offset = slot * 68;
            if (strcmp(g_gtmenu_page_img_cache_names + offset, name) == 0) {
                found = slot;
                *pos = *(int *)((char *)&g_gtmenu_page_img_cache_vram + offset);
            }
            slot++;
            if (found < 0) {
                continue;
            }
        }
        break;
    }
    return found;
}

void cursor_history_clear(void)
{
    *(char *)&g_gtmenu_cursor_history_idx = 0;
    crt_memcpy((int)g_gtmenu_page_img_cache_names, 0, 0x880);
}

/* Store a page image's name and VRAM position in the next slot of the 32-slot ring. */

static void cursor_history_push(int name, int x, int y)
{
    cursor_history_set(g_gtmenu_cursor_history_idx, name, x, y);
    g_gtmenu_cursor_history_idx++;
    if (g_gtmenu_cursor_history_idx >= 32) {
        g_gtmenu_cursor_history_idx = 0;
    }
}
