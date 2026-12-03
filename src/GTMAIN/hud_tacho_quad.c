#include "gt_render.h"
#include "gtmain_internal.h"

typedef struct {
    short x;
    short y;
} TachPoint;

typedef struct {
    TachPoint pts[4];
} TachTick;

typedef struct Tachometer {
    short redline_rpm;
    short max_rpm;
    short max_rpm_round;
    short num_ticks;
    short redline_idx;
    short padA;
    TachTick ticks[1];
} Tachometer;

void init_tachometer(Tachometer *tach)
{
    int thousands;
    int n;
    int mr;
    int last;
    int i;
    int j;
    int tick_pos;

    mr = tach->max_rpm;
    n = mr + 999;
    thousands = n / 1000;
    tach->max_rpm_round = thousands * 1000;
    n = thousands * 4 - 1;
    tach->num_ticks = n;
    tach->redline_idx = tach->redline_rpm / 250;
    last = thousands * 4 - 2;

    for (i = 0; i <= last; i++) {
        tick_pos = i & 3;
        if (tick_pos == 0) {
            tick_pos = 512;
        } else if ((i & 1) == 0) {
            tick_pos = 534;
        } else {
            tick_pos = 556;
        }
        tach->ticks[i].pts[1].x = tick_pos;
        tick_pos = 624;
        tach->ticks[i].pts[2].x = tick_pos;
        tick_pos = 512;
        tach->ticks[i].pts[1].y = 0;
        tach->ticks[i].pts[2].y = 0;
        tach->ticks[i].pts[3].x = tick_pos;
        tach->ticks[i].pts[3].y = 0;
        tick_pos = (i * 2298) / last + 1399;
        for (j = 0; j < 3; j++) {
            rotate_meter_point(&tach->ticks[i].pts[j + 1].x, (short)tick_pos, 0, 0);
        }
        tach->ticks[i].pts[0].x = 416;
        tach->ticks[i].pts[0].y = 0;
        rotate_meter_point(&tach->ticks[i].pts[0].x, (short)tick_pos, 0, 0);
    }
}

struct TimBlock;
int tim_upload_block(struct TimBlock *block, int xy, int wh);

int load_tim_pixels(char *base, int vram_xy)
{
    int *hdr = (int *)base;
    char *data = base + 8;

    if (hdr[1] & 8) {
        data = base + (hdr[2] + 8);
    }
    tim_upload_block(data, vram_xy, -1);
    return (int)(data + *(int *)data);
}

extern unsigned char k_gtmain_race_panel_tim_gtzip[988];

int gtzip_unpack();

void load_race_tims(void)
{
    int tim[2048];

    gtzip_unpack((int)tim, (int)k_gtmain_race_panel_tim_gtzip);
    load_tim_pixels(tim, 0xe70140);
    tim_upload_block(&tim[2], 0xff0140, -1);
    load_wheel_icon_tim();
}

struct TexturedQuad {
    unsigned int tag;
    unsigned int rgb_code;
    short x0, y0;
    unsigned char u0, v0;
    short clut;
    short x1, y1;
    unsigned char u1, v1;
    short tpage;
    short x2, y2;
    unsigned char u2, v2;
    short bottom_left_padding;
    short x3, y3;
    unsigned char u3, v3;
    short bottom_right_padding;
};

static struct TexturedQuad *emit_hud_textured_quad(unsigned int *ot, struct TexturedQuad *poly, int x, int y, int u, int v)
{
    int u1, v2;
    unsigned int p8;
    unsigned int ot_next;
    poly->tag = 0x09000000;
    poly->rgb_code = 0x2c808080;
    poly->x0 = x;
    poly->y0 = y;
    poly->x1 = x + 144;
    poly->y1 = y;
    poly->x2 = x;
    poly->y2 = y + 24;
    poly->x3 = x + 144;
    poly->y3 = y + 24;
    poly->clut = 16340;
    poly->tpage = 5;
    u1 = u - 112;
    poly->v0 = v;
    poly->v1 = v;
    v2 = v + 24;
    poly->u1 = u1;
    poly->u3 = u1;
    p8 = (unsigned int)poly << 8;
    poly->u0 = u;
    poly->u2 = u;
    poly->v2 = v2;
    poly->v3 = v2;
    LWL_OFF(ot_next, ot, 2);
    SWL_OFF(p8, ot, 2);
    SWL_OFF(ot_next, poly, 2);
    return poly + 1;
}
