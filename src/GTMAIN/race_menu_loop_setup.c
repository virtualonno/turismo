#include "gt_config.h"
#if GT_LOCALE_US
#define RACE_MENU_FONT_INIT load_font_page
#else
#define RACE_MENU_FONT_INIT font_init_alias
#endif
#if !GT_LOCALE_EU
#include "frame_loop.h"
#include "player_pad.h"
extern KeyRepeat g_key_repeat_default;
void menu_system_draw(void);
int menu_system_done(void);
int menu_system_update(void);
void kanji_cache_flush(void);
void menu_setup_ot_buffers(void);
void video_set_mode(int);
void video_set_vsync_interval(int);
void video_set_bg_color(unsigned char, unsigned char, unsigned char, unsigned char);
void RACE_MENU_FONT_INIT(int page);
void *crt_memset(void *buf, int c, unsigned int n);
void race_menu_loop_setup(FrameLoop *loop)
{
    menu_setup_ot_buffers();
    video_set_mode(1);
    g_key_repeat_default.delay = 30;
    g_key_repeat_default.repeat = 10;
    video_set_vsync_interval(1);
    video_set_bg_color(1, 0, 0, 0);
    RACE_MENU_FONT_INIT(5);
    crt_memset(loop, 0, sizeof(*loop));
    loop->draw = menu_system_draw;
    loop->update = (void (*)())menu_system_update;
    loop->is_done = menu_system_done;
    loop->after_flip = kanji_cache_flush;
}
#endif
