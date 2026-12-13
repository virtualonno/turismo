#include <strings.h>
#include "menu_context.h"
#include "gtos_internal.h"

int invoke_callback(int (*fn)(void))
{
    return fn();
}

char *strip_arcade_prefix(char *str)
{
    if (strncmp(str, "ARCADE ", 7) == 0) {
        str += 7;
    }
    return str;
}

/* Menu screen stack: puts a screen on top; -1 when all sixteen are in use. */

int menu_stack_push(struct GTScreenDescriptor *screen)
{
    struct MenuContext *menu = g_gtos_active_menu_ctx;

    if (menu->depth >= 15) {
        return -1;
    }
    menu->depth++;
    menu->screens[menu->depth] = screen;
    return 0;
}

/* Menu screen stack: returns to the previous screen; -1 when only the first is left. */

int menu_pop_screen(void)
{
    struct MenuContext *menu = g_gtos_active_menu_ctx;
    int ret;

    if (menu->depth > 0) {
        menu->depth--;
        ret = 0;
    } else {
        ret = -1;
    }
    return ret;
}

/* Menu screen stack: puts a screen in place of the top one. */

static void menu_replace_screen(struct GTScreenDescriptor *screen)
{
    struct MenuContext *menu = g_gtos_active_menu_ctx;

    menu->screens[menu->depth] = screen;
}

/* Menu: sets the running menu's byte at 0x102. */

void menu_set_fade_speed(int mode)
{
    g_gtos_active_menu_ctx->footer_mode = mode;
}

/* Menu colours: palette entry index as packed 0xBBGGRR, scaled by level out of 255. */
static struct {
    unsigned char rgb[26][3];
    unsigned char padding[2];
} k_gtos_ui_rgb_palette = {
    {
        { 209,  79,   0 }, {  45,  45,  45 }, { 209, 209,   0 }, { 255, 255, 255 },
        { 255,   0,   0 }, {  40,  76, 220 }, { 166, 228, 244 }, { 154, 121, 184 },
        {  45,  45,  45 }, { 209,  79,   0 }, {  60,  56, 200 }, {  40,  76, 220 },
        {   0, 132, 140 }, { 181,  25,  25 }, { 255, 148,   0 }, {  82,  82, 156 },
        {  99,  99,  99 }, {  49,  49,  49 }, {  44,  22, 170 }, { 216, 207,  50 },
        { 172, 195, 226 }, { 181, 104,  85 }, { 189, 169,  50 }, {  50, 190, 130 },
        {  90, 190,  50 }, {   0,   0,   0 },
    }
};

int menu_palette_color(int index, int level)
{
    unsigned char *rgb = k_gtos_ui_rgb_palette.rgb[index];

    return ((level * rgb[0] / 255) & 0xff) | (((level * rgb[1] / 255) & 0xff) << 8) | (((level * rgb[2] / 255) & 0xff) << 16);
}

int menu_gray_color(int gray)
{
    int ch;

    ch = gray & 0xff;
    return ch | ch << 8 | ch << 0x10;
}
