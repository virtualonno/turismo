#include <sys/types.h>
#include <stdio.h>
#include "menu_context.h"
#include "gtmain_internal.h"
#include "texture_cache.h"

extern int blink_pattern;
extern const char menu_escape_debug[20];
int menu_call_callback(int (*fn)(void));
int menu_stack_pop(void);
int menu_poll_pads();
void menu_slide_start(signed char slide);
void menu_step_slide_transition(void);
void kanji_disable(void);

/* One frame of the running menu: steps the slide and the blink phases, runs the top
   screen's update and acts on the stack action it returns. */
int menu_system_update(void)
{
    struct MenuContext *menu;
    unsigned char pulse;
    unsigned char blink;
    int phase;
    int slide;
    int result;
    int input;
    int depth;
    struct GTScreenDescriptor *screen;
    int action;
    int flags;
    unsigned short trig;
    int dir;
    int top;
    int resumed_depth;
    int pushed_depth;

    menu = (struct MenuContext *)g_gtmain_menu_runner_ptr;
    kanji_disable();
    menu_set_fade_speed(4);
    pulse = *(unsigned char *)pulse_phase;
    *pulse_phase = pulse + 1;
    if ((unsigned char)(pulse << 0x18 >> 0x18 < 0x10) == 0) {
        *pulse_phase = 0;
    }
    blink = *(unsigned char *)blink_phase;
    *(char *)blink_phase = blink + 1;
    if ((unsigned char)(blink << 0x18 >> 0x18 < 0x20) == 0) {
        *(char *)blink_phase = 0;
    }
    phase = *(char *)blink_phase;
    blink_on = (char)((unsigned int)blink_pattern >> phase & 1);
    slide = menu->slide;
    if (slide != 0) {
        menu_step_slide_transition();
    }
    if (menu_poll_pads() == 0) {
        result = 0;
        return result;
    }
    if ((unsigned char)((unsigned int)((unsigned char)menu->slide - 0x3) < 2) != 0) {
        menu->active[0] = 0;
        menu->active[1] = 0;
        input = 0;
    } else {
        input = 1;
        menu->active[0] = 1;
        menu->active[1] = 1;
    }
    depth = menu->depth;
    screen = menu->screens[depth];
    action = menu_call_callback(screen->update);
    if (input != 0) {
        switch (action) {
        case MENU_ACTION_STAY:
            flags = *(char *)&screen->flags;
            trig = menu->pad[0].trig;
            result = 1;
            if (flags != 1) {
                return result;
            }
            if ((trig & 8) == 0) {
                result = 1;
                return result;
            }
            menu->exiting = 1;
            break;
        case MENU_ACTION_SLIDE_LEFT:
            menu->leaving = screen;
            dir = MENU_SCREEN_SLIDE_LEFT;
            menu_slide_start(dir);
            break;
        case MENU_ACTION_SLIDE_RIGHT:
            menu->leaving = screen;
            dir = MENU_SCREEN_SLIDE_RIGHT;
            menu_slide_start(dir);
            break;
        case MENU_ACTION_ESCAPE:
            menu->exiting = 1;
            printf((int)menu_escape_debug);
            result = 1;
            return result;
        case MENU_ACTION_POP:
            if (menu_stack_pop() < 0) {
                menu->exiting = 1;
            } else {
                top = menu->depth;
                menu_call_callback(menu->screens[top]->resume);
            }
            menu->leaving = screen;
            dir = MENU_SCREEN_SLIDE_DOWN;
            menu_slide_start(dir);
            break;
        case MENU_ACTION_POP_TWO:
            if (menu_stack_pop() < 0) {
                menu->exiting = 1;
            }
            if (menu_stack_pop() < 0) {
                menu->exiting = 1;
            } else {
                resumed_depth = menu->depth;
                menu_call_callback(menu->screens[resumed_depth]->resume);
            }
            menu->leaving = screen;
            dir = MENU_SCREEN_SLIDE_DOWN;
            menu_slide_start(dir);
            break;
        case MENU_ACTION_PUSH:
            pushed_depth = menu->depth;
            menu->leaving = screen;
            menu_call_callback(menu->screens[pushed_depth]->init);
            dir = MENU_SCREEN_SLIDE_UP;
            menu_slide_start(dir);
            break;
        }
    }
    result = 1;
    return result;
}

int menu_screen_noop(void)
{
    return 0;
}

/* The kanji glyph cache: a 0x830-byte cache record whose glyphs reach VRAM
   after each flip while kanji text is enabled. */

extern short kanji_cache_rect[4];
extern char g_gtmain_shared_kanji_cache[0x830];
asm("\t.extern\tg_gtmain_shared_kanji_cache, 0x830\n");
void glyph_cache_reset();

void kanji_cache_flush(void)
{
    if (kanji_enabled) {
        glyph_cache_flush(g_gtmain_shared_kanji_cache);
    }
}

void kanji_cache_init(void)
{
    struct TextureCache *cache;

    cache = (struct TextureCache *)g_gtmain_shared_kanji_cache;
    glyph_cache_reset(cache);
    ((struct TextureCache *)g_gtmain_shared_kanji_cache)->next = ((struct TextureCache *)g_gtmain_shared_kanji_cache)->pool;
    ((struct TextureCache *)g_gtmain_shared_kanji_cache)->entries = ((struct TextureCache *)g_gtmain_shared_kanji_cache)->pool;
    cache->pixels = ((struct TextureCache *)g_gtmain_shared_kanji_cache)->pool + sizeof(cache->pool);
    ((struct TextureCache *)g_gtmain_shared_kanji_cache)->clut = 0x114;
    ((struct TextureCache *)g_gtmain_shared_kanji_cache)->tpage = 0x220;
    glyph_cache_set_rect((struct Tex *)cache, (struct Rect *)kanji_cache_rect);
    ((struct TextureCache *)g_gtmain_shared_kanji_cache)->color = 0x02c0c0c0;
}
