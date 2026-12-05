#include <sys/types.h>
#include "race_font.h"

extern char g_gtmain_eu_str_loading[];
void font_set_face(int font);
void font_set_tint(unsigned int rgb);
int font_string_width(int font, char *s);
int font_print_string(int ot, int x, int y, int text);
u_long *video_ot_last_tag(int buffer_select);

int draw_loading_banner(void)
{
    int label;
    int v2;
    u_long *v3;

    label = (int)g_gtmain_eu_str_loading;
    v2 = font_string_width(3, label);
    font_set_face(RACE_FONT_24);
    font_set_tint(0x808080);
    v3 = video_ot_last_tag(0);
    return font_print_string(v3, 0x140 - v2 >> 1, 0x6c, label);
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

#ifdef VERSION_WEST
#include <sys/types.h>
#include <libetc.h>
#include "frame_loop.h"

void load_font_page(int);
int draw_loading_banner(void);
void loading_banner_tick(void);
int loading_banner_done(void);
void video_set_mode(int);
void video_set_disp_mask(int);
void ot_init_buffers(int, int, int);
void prim_buf_init(int, int, int);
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

    ot_init_buffers((int)ot0, (int)ot1, 32);
    prim_buf_init((int)packet0, (int)packet1, sizeof(packet0));
#ifdef REGION_PAL
    video_set_mode(33);
#else
    video_set_mode(1);
#endif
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
