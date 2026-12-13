#include "choice.h"
#include "setting_slider.h"
#include "tune_setting.h"
#include "gtmain_internal.h"

enum {
    TUNE_PREVIEW_SIDE_A = 0,
    TUNE_PREVIEW_SIDE_B = 1,
    TUNE_PREVIEW_DUAL = 2,
    TUNE_PREVIEW_TRIPLE = 3
};

extern struct TuneSpriteEntry g_gtmain_tune_diagram_sprites[];
void *add_sprite_prim(unsigned int *ot, unsigned int xy0, unsigned int uv0, unsigned int wh, unsigned int rgb0);

void tune_diagram_sprite_draw(int ot, int x, int y, int sprite_idx, int color)
{
    int xy = (x & 0xffff) | (y << 16);
    struct TuneSpriteEntry *s = &g_gtmain_tune_diagram_sprites[sprite_idx];
    add_sprite_prim(ot, xy, s->uvclut, s->wh, color);
}

typedef struct {
    char b[96];
} TuneCarRecordSnapshot;

typedef struct {
    short lead_padding;
    short mid_padding;
    short before_limit_padding;
    unsigned short f6;
    short f8;
} TuneSliderItem;

typedef struct {
    int buf_f0[2];
    int buf_e8[27];
    int buf_7c[15];
} TuneDynoWorkBuf;

extern char g_gtmain_active_slider_selected_idx[];
extern TuneSliderItem *g_gtmain_active_slider_items_ptr;

/* Position and sprite rows include a mode byte and sentinel. */
TuneDiagramPartRow k_gtmain_diagram_layout_suspension[5] = {
    { 8, 128, 4, 0 },
    { 56, 128, 6, 1 },
    { 128, 128, 8, 0 },
    { 240, 120, 10, 1 },
    { -1, -1, -1, -1 },
};
TuneDiagramPartRow k_gtmain_diagram_layout_camber[7] = {
    { 112, 120, 24, 0 },
    { 108, 172, 28, 0 },
    { 132, 124, 27, 0 },
    { 176, 120, 25, 1 },
    { 196, 172, 29, 1 },
    { 172, 124, 26, 1 },
    { -1, -1, -1, -1 },
};
TuneDiagramPartRow k_gtmain_diagram_layout_stabilizer[3] = {
    { 76, 96, 12, 0 },
    { 192, 96, 13, 1 },
    { -1, -1, -1, -1 },
};
TuneDiagramPartRow k_gtmain_diagram_layout_brake[5] = {
    { 8, 128, 5, 0 },
    { 56, 128, 7, 1 },
    { 128, 128, 9, 0 },
    { 240, 120, 11, 1 },
    { -1, -1, -1, -1 },
};
TuneDiagramPartRow k_gtmain_diagram_layout_downforce[5] = {
    { 8, 144, 14, 0 },
    { 56, 112, 15, 1 },
    { 104, 144, 16, 0 },
    { 264, 112, 17, 1 },
    { -1, -1, -1, -1 },
};
TuneDiagramPartRow k_gtmain_diagram_layout_empty[1] = {
    { -1, -1, -1, -1 },
};
static TuneDiagramPartRow *k_gtmain_diagram_layout_table[7] = {
    (void *)&k_gtmain_diagram_layout_suspension, (void *)&k_gtmain_diagram_layout_brake, (void *)&k_gtmain_diagram_layout_camber, (void *)&k_gtmain_diagram_layout_stabilizer,
    (void *)&k_gtmain_diagram_layout_empty, (void *)&k_gtmain_diagram_layout_downforce, (void *)&k_gtmain_diagram_layout_empty,
};
extern int g_gtmain_tune_help_text_ptr;

void rebuild_player_car_spec(void);
void tune_help_text_draw(int ot, int text, int x, int y, int shade);
void dyno_chart_draw(int ot, int x, int y, int alpha, struct DynoData *data, int curve_alpha, int px, int py, int tx, int ty, int draw_axes, int draw_text);
struct GearChart;
struct DynoCurve;
void dyno_bounds_update(struct DynoData *dyno, struct GearChart *chart, struct DynoCurve *curve);
void dyno_bounds_reset(struct DynoData *dyno);
void setting_slider_list_draw(unsigned int *ot, SettingSliderList *list, int x, int top, int unused, int shade);
struct DynoCurve;
int car_measure_dyno(void *spec, void *chart, struct DynoCurve *curve);
void *add_tpage_prim(unsigned int *ot, unsigned short tpage);

int tune_setting_draw(int ot, int origin_x, int origin_y, int screen_state, int shade)
{
    TuneCarRecordSnapshot saved;
    TuneDynoWorkBuf w;
    int half;
    int s0_flag;
    int s4_val;
    int c0, c1;
    unsigned int col0, col1;
    unsigned int hi;

    half = shade >> 1;
    saved = *(TuneCarRecordSnapshot *)g_gtmain_tune_car_record_ptr;

    c0 = shade / 6;
    c1 = shade >> 1;
    s0_flag = *(signed char *)g_gtmain_active_slider_selected_idx;
    s4_val = *(signed char *)&g_gtmain_setup_selected_category;
    if (s0_flag == 0) {
        c0 = c1;
        c1 = shade / 6;
    }
    col0 = (c0 & 0xff) | ((c0 & 0xff) << 8) | ((c0 & 0xff) << 16) | 0x03000000;
    col1 = (c1 & 0xff) | ((c1 & 0xff) << 8) | ((c1 & 0xff) << 16) | 0x03000000;

    hi = *(unsigned char *)g_gtmain_tune_part_preview_style >> 4;
    switch (hi) {
    case 4:
        {
            TuneSliderItem *obj = g_gtmain_active_slider_items_ptr;
            int old_f8 = obj->f8;
            obj->f8 = obj->f6 - 1;
            tune_setting_write(s4_val, *(signed char *)&g_gtmain_tune_setup_tab_index);
            dyno_bounds_reset(w.buf_f0);
            car_measure_dyno(g_gtmain_car_specs, w.buf_7c, w.buf_e8);
            dyno_bounds_update(w.buf_f0, w.buf_7c, w.buf_e8);
            obj->f8 = old_f8;
            tune_setting_write(s4_val, *(signed char *)&g_gtmain_tune_setup_tab_index);
            car_measure_dyno(g_gtmain_car_specs, w.buf_7c, w.buf_e8);
            dyno_chart_draw(ot, origin_x + 176, origin_y + 80, shade, w.buf_f0, shade, origin_x + 140, origin_y + 100, origin_x + 140, origin_y + 132, 1, 1);
            *(TuneCarRecordSnapshot *)g_gtmain_tune_car_record_ptr = saved;
            ot += 4;
            rebuild_player_car_spec();
            half >>= 2;
        }
        break;
    case 6:
        tune_setting_write(s4_val, *(signed char *)&g_gtmain_tune_setup_tab_index);
        gear_chart_draw(ot, origin_x + 176, origin_y + 102, shade, s0_flag, origin_x + 32, origin_y + 110);
        *(TuneCarRecordSnapshot *)g_gtmain_tune_car_record_ptr = saved;
        ot += 4;
        rebuild_player_car_spec();
        half >>= 2;
        break;
    default:
        {
            TuneDiagramPartRow *p = k_gtmain_diagram_layout_table[hi];
            for (;; p++) {
                unsigned int col = col0;
                switch (p->mode) {
                case TUNE_DIAGRAM_END:
                    break;
                case TUNE_DIAGRAM_SECONDARY:
                    col = col1;
                    /* fall through */
                case TUNE_DIAGRAM_PRIMARY:
                default:
                    tune_diagram_sprite_draw(ot, origin_x + p->x, origin_y + p->y, p->spr, col);
                    continue;
                }
                break;
            }
        }
        break;
    }

    col0 = (half & 0xff) | ((half & 0xff) << 8) | ((half & 0xff) << 16) | 0x03000000;
    switch (*(unsigned char *)g_gtmain_tune_part_preview_style & 0xf) {
    case TUNE_PREVIEW_SIDE_A:
        tune_diagram_sprite_draw(ot, origin_x + 56, origin_y + 112, 0, col0);
        break;
    case TUNE_PREVIEW_SIDE_B:
        tune_diagram_sprite_draw(ot, origin_x + 56, origin_y + 96, 1, col0);
        break;
    case TUNE_PREVIEW_DUAL:
        tune_diagram_sprite_draw(ot, origin_x + 112, origin_y + 112, 2, col0);
        tune_diagram_sprite_draw(ot, origin_x + 160, origin_y + 112, 3, col0);
        break;
    case TUNE_PREVIEW_TRIPLE:
        tune_diagram_sprite_draw(ot, origin_x + 8, origin_y + 112, 2, col0);
        tune_diagram_sprite_draw(ot, origin_x + 56, origin_y + 112, 3, col0);
        tune_diagram_sprite_draw(ot, origin_x + 104, origin_y + 112, 0, col0);
        break;
    }

    add_tpage_prim(ot, 569);
    setting_slider_list_draw(ot, &tune_setting_selection, origin_x + 16, origin_y + 48, screen_state, shade);
    tune_help_text_draw(ot, g_gtmain_tune_help_text_ptr, origin_x, origin_y, shade);
    return 0;
}

/* Tune setting screen entry: resets the setting adjuster. */

int tune_setting_init(void)
{
    setting_slider_reset((struct SettingSliderList *)&tune_setting_selection);
    return 0;
}

/* Tune file screen: the tune screens' part sprites, each at its own place. */
static TuneDiagramPartRow tune_part_sprites[17] = {
    { 8, 158, 4, 0 },
    { 56, 158, 6, 0 },
    { 128, 158, 8, 0 },
    { 240, 150, 10, 0 },
    { 8, 150, 24, 0 },
    { 72, 150, 25, 0 },
    { 76, 48, 12, 0 },
    { 192, 48, 13, 0 },
    { 8, 174, 14, 0 },
    { 56, 142, 15, 0 },
    { 104, 174, 16, 0 },
    { 264, 142, 17, 0 },
    { 56, 48, 1, 0 },
    { 8, 142, 2, 0 },
    { 56, 142, 3, 0 },
    { 104, 142, 0, 0 },
    { -1, -1, -1, -1 },
};
void menu_bgm_poll(void);

void tune_part_sprites_draw(int ot, int x, int y, int shade)
{
    TuneDiagramPartRow *p = tune_part_sprites;
    int level;
    int color;
    menu_bgm_poll();
    level = (shade >> 3) & 0xff;
    color = level | (level << 8) | (level << 16) | 0x03000000;
    while (p->mode >= 0) {
        tune_diagram_sprite_draw(ot, x + p->x, y + p->y, p->spr, color);
        p++;
    }
    add_tpage_prim(ot, 569);
}

/* Choice prompt: open it with the first option selected. */

void choice_open_first(Choice *choice)
{
    choice->selected = 0;
    choice->countdown = 12;
}

/* Choice prompt: open it with the second option selected. */

void choice_open_second(Choice *choice)
{
    choice->selected = 1;
    choice->countdown = 12;
}

/* Choice prompt: restart its slide-in, keeping the selection. Nothing calls it. */

static void choice_reopen(Choice *choice)
{
    choice->countdown = 12;
}

/* Choice prompt input: left and right pick an option once the box has slid in.
 * Returns the option confirmed, -2 when cancelled and -1 otherwise. */

#if defined(VERSION_US) || defined(VERSION_EU)
void play_sfx_pan(int, int, int, int);
int choice_input(Choice *choice, unsigned short *pad)
{
    int result = -1;
    if (choice->countdown <= 0) {
        unsigned int keys = pad[2] | pad[4];
        if (keys & 0x80) {
            play_sfx_pan(0, 16384, 64, 0);
            choice->selected = 0;
        }
        if (keys & 0x20) {
            play_sfx_pan(0, 16384, 64, 0);
            choice->selected = 1;
        }
        if (pad[2] & 0x6000) {
            result = choice->selected;
        }
        if (pad[2] & 0x9000) {
            result = -2;
        }
    }
    return result;
}
#else
int choice_input(Choice *choice, unsigned short *pad)
{
    int result = -1;
    if (choice->countdown <= 0) {
        unsigned int keys = pad[2] | pad[4];
        if (keys & 0x80) {
            play_sfx_pan(0, 16384, 64, 0);
            choice->selected = 0;
        }
        if (keys & 0x20) {
            play_sfx_pan(0, 16384, 64, 0);
            choice->selected = 1;
        }
        if (pad[2] & 0x6000) {
            result = choice->selected;
        }
        if (pad[2] & 0x9000) {
            result = -2;
        }
    }
    return result;
}
#endif
