#include "gt_config.h"
#if GT_LOCALE_EU
#include "frame_loop.h"
#include "player_pad.h"
extern KeyRepeat g_key_repeat_default;
extern int g_gtmain_eu_key_repeat_rate;
void menu_system_draw(void);
int menu_system_done(void);
int menu_system_update(void);
void kanji_cache_flush(void);
void menu_setup_ot_buffers(void);
void video_set_mode(int video_flags);
void video_set_vsync_interval(int interval);
void video_set_bg_color(unsigned char isbg, unsigned char r, unsigned char g, unsigned char b);
void load_font_page(int);
void *crt_memset(void *buf, int c, unsigned int n);
void race_menu_loop_setup_eu(FrameLoop *loop)
{
    menu_setup_ot_buffers();
    video_set_mode(0x21);
    *(char *)&g_key_repeat_default = 0x1e;
    *(char *)&g_gtmain_eu_key_repeat_rate = 0xa;
    video_set_vsync_interval(1);
    video_set_bg_color(1, 0, 0, 0);
    load_font_page(5);
    crt_memset(loop, 0, sizeof(*loop));
    loop->draw = menu_system_draw;
    loop->update = (void (*)())menu_system_update;
    loop->is_done = menu_system_done;
    loop->after_flip = kanji_cache_flush;
}
#endif
