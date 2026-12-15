#include "gt_config.h"
#include "region.h"
#include <sys/types.h>
#include "race_font.h"

extern char g_gtmain_eu_str_loading[];
void font_set_face(int font);
void font_set_tint(unsigned int rgb);
int font_string_width(int font, char *s);
void font_print_string(void *ot, int x, int y, const char *text);
u_long *video_ot_last_tag(int buffer_select);

void draw_loading_banner(void)
{
    int label;
    int text_width;
    u_long *ot_tail;

    label = (int)g_gtmain_eu_str_loading;
    text_width = font_string_width(3, label);
    font_set_face(RACE_FONT_24);
    font_set_tint(0x808080);
    ot_tail = video_ot_last_tag(0);
    font_print_string(ot_tail, (0x140 - text_width) >> 1, 0x6c, label);
}

int g_gtmain_eu_font_load_countdown = 0;

void loading_banner_tick(void)
{
    g_gtmain_eu_font_load_countdown--;
}

extern int g_gtmain_eu_font_load_countdown;

int loading_banner_done(void)
{
    return (unsigned char)(g_gtmain_eu_font_load_countdown == 0);
}

#if GT_LOCALE_WEST
#include <sys/types.h>
#include <libetc.h>
#include "frame_loop.h"

void load_font_page(int);
void draw_loading_banner(void);
void loading_banner_tick(void);
int loading_banner_done(void);
void video_set_mode(int);
void video_set_disp_mask(int);
void ot_init_buffers(unsigned long *ot0, unsigned long *ot1, unsigned int limit);
void prim_buf_init(char *pool0, char *pool1, int size);
void video_set_bg_color(unsigned char, unsigned char, unsigned char, unsigned char);
void video_set_vsync_interval(int);
void *crt_memset(void *, int, unsigned int);

void show_loading_screen_west(void)
{
    FrameLoop config;
    int ot0[32];
    int ot1[32];
    int packet0[2048];
    int packet1[2048];

    ot_init_buffers((unsigned long *)ot0, (unsigned long *)ot1, 32);
    prim_buf_init((char *)packet0, (char *)packet1, sizeof(packet0));
    video_set_mode(GTOS_MENU_DISP_MODE);
    crt_memset(&config, 0, sizeof(config));
    config.draw = (void (*)())draw_loading_banner;
    config.update = loading_banner_tick;
    config.is_done = loading_banner_done;
    video_set_vsync_interval(1);
    video_set_bg_color(1, 0, 0, 0);
    VSync(0);
    video_set_disp_mask(0);
    VSync(0);
    load_font_page(5);
    g_gtmain_eu_font_load_countdown = 4;
    run_frame_loop(&config);
}
#endif
