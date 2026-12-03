#if (!defined(VERSION_US) && !defined(VERSION_EU)) || defined(GTOS_MENU_INIT_BODY)
#include "frame_loop.h"
#include "player_pad.h"

#ifdef VERSION_US
extern KeyRepeat g_gtos_pad_repeat_delay_us;
#define MENU_KEY_REPEAT g_gtos_pad_repeat_delay_us
#define MENU_DISP_MODE  1
#elif defined(VERSION_EU)
extern KeyRepeat g_gtos_pad_repeat_delay_eu;
#define MENU_KEY_REPEAT g_gtos_pad_repeat_delay_eu
#define MENU_DISP_MODE  0x21
#else
extern KeyRepeat g_gtos_key_repeat_default;
#define MENU_KEY_REPEAT g_gtos_key_repeat_default
#define MENU_DISP_MODE  1
#endif

void menu_draw_frame(void);
int menu_is_exiting(void);
int menu_update_frame(void);
void kanji_cache_flush(void);
void menu_setup_ot_buffers(void);
void disp_init_mode(int);
void disp_set_vsync(int);
void disp_set_bg_color(unsigned char isbg, unsigned char r, unsigned char g, unsigned char b);
void font_init_alias(int);
void *crt_memset(void *, int, unsigned int);

void menu_init(FrameLoop *loop)
{
    menu_setup_ot_buffers();
    disp_init_mode(MENU_DISP_MODE);
    MENU_KEY_REPEAT.delay = 30;
    MENU_KEY_REPEAT.repeat = 10;
    disp_set_vsync(1);
    disp_set_bg_color(1, 0, 0, 0);
    font_init_alias(5);
    crt_memset(loop, 0, sizeof(*loop));
    loop->draw = menu_draw_frame;
    /* frame_loop_exec ignores update's return value; menu_update_frame returns int. */
    loop->update = (void (*)(void))menu_update_frame;
    loop->is_done = menu_is_exiting;
    loop->after_swap = kanji_cache_flush;
}
#endif
