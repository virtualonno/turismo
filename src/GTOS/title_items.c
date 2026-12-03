#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "gtos_internal.h"

/* Title menu items: bit i of shown loads item i's picture (image i + 4) into
   VRAM, a clear bit the plain picture under it (image i). */

#if defined(VERSION_US) || defined(VERSION_EU)
#define IMAGE_BYTES 27840
#else
#define IMAGE_BYTES 26880
#endif

#if defined(VERSION_US)
extern char g_gtos_us_shared_scratch_buf[];
#elif defined(VERSION_EU)
extern char g_gtos_eu_shared_scratch_buf[];
#else
extern char g_gtos_jp_shared_scratch_buf[];
#endif

void title_show_items(int shown)
{
    int i = 0;
    int image;

    do {
        image = (shown & 1) * 4 + i;
#if defined(VERSION_US)
        LoadImage((RECT *)g_gtos_title_btn_vram_rects_jp + i, (u_long *)(g_gtos_us_shared_scratch_buf + image * IMAGE_BYTES));
#elif defined(VERSION_EU)
        LoadImage((RECT *)g_gtos_title_btn_vram_rects_jp + i, (u_long *)(g_gtos_eu_shared_scratch_buf + image * IMAGE_BYTES));
#else
        LoadImage((RECT *)g_gtos_title_btn_vram_rects_jp + i, (u_long *)(g_gtos_jp_shared_scratch_buf + image * IMAGE_BYTES));
#endif
        DrawSync(0);
        ++i;
        shown >>= 1;
    } while (i < 4);
}

/* Title menu cursor blink: the item under the cursor shows for part of each
   12-frame cycle, the other items always. */

void title_blink_cursor(void)
{
    int on = g_gtos_title_cursor_blink_frame >= 5;
    int cursor = g_gtos_title_cursor_index;
    title_show_items((on << cursor) | ~(1 << cursor));
}

#if defined(VERSION_US)
#define IDLE_TIMEOUT_FRAMES (30 * 60)
#elif defined(VERSION_EU)
#define IDLE_TIMEOUT_FRAMES (30 * 50)
#else
#define IDLE_TIMEOUT_FRAMES (15 * 60)
#endif

int g_gtos_title_cursor_blink_frame = 0;
int g_gtos_title_cursor_index = 0;
int g_gtos_title_idle_demo_timer = 0;
int g_gtos_title_exit_flag = 0;

enum {
    TITLE_DPAD_NONE = 0,
    TITLE_DPAD_UP = 0x10,
    TITLE_DPAD_RIGHT = 0x20,
    TITLE_DPAD_DOWN = 0x40,
    TITLE_DPAD_LEFT = 0x80
};

void title_screen_update(void)
{
    unsigned short buttons;

    gtos_pad_update();
    if (++g_gtos_title_cursor_blink_frame >= 12) {
        g_gtos_title_cursor_blink_frame = 0;
    }
    buttons = ((GtosControllerInputState *)read_pad0_state())->pressed;
    if (buttons != 0) {
        g_gtos_title_idle_demo_timer = IDLE_TIMEOUT_FRAMES;
    }
    switch (buttons & 0xf0) {
    case TITLE_DPAD_NONE:
        if (buttons & 0x6008) {
            g_gtos_title_exit_flag = 1;
            play_sfx_centred(4);
            title_show_items(1 << g_gtos_title_cursor_index);
        }
        break;
    case TITLE_DPAD_UP:
    case TITLE_DPAD_DOWN:
        play_sfx_centred(0);
        g_gtos_title_cursor_index ^= 2;
        break;
    case TITLE_DPAD_RIGHT:
    case TITLE_DPAD_LEFT:
        play_sfx_centred(0);
        g_gtos_title_cursor_index ^= 1;
        break;
    }
    if (--g_gtos_title_idle_demo_timer == 0) {
        title_show_items(0);
        g_gtos_title_exit_flag = 1;
    }
}

#if defined(VERSION_US) || defined(VERSION_EU)

#endif
