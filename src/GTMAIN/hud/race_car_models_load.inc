#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "../gtmain_internal.h"
#include "graphics/graphics_decls.h"
#include "car/car_model_load.h"
#include "../race_entry.h"



int load_race_car_models(void)
{
    char *bufs[6];
    unsigned char *s;
    char *p;
    char *q;
    int n;
    int i;
    unsigned int enabled;

    g_gtmain_total_entrant_slots = 6;
    n = g_gtmain_configured_car_count;
    s = (unsigned char *)(((unsigned)g_gtmain_session_settings + n) - n);
    g_gtmain_active_car_count = n;
#if GT_LOCALE_WEST
    if (g_gtmain_active_event_kind == 1) {
        enabled = s[10102];
        if (enabled)
            g_gtmain_active_car_count = n + 1;
    }
#else
    if (g_gtmain_active_event_kind == 1 && replay_mode == 0) {
        enabled = s[10098];
        if (enabled)
            g_gtmain_active_car_count = n + 1;
    }
#endif
    if (g_gtmain_race_display_timing_0 != 0) {
#if GT_LOCALE_WEST
        sync_replay_car_count_west();
#endif
        return 0;
    }
    g_gtmain_race_display_timing_0 = 1;
    g_gtmain_race_display_img_ready = 0;
    setup_car_entries();
    for (i = 0; i < 6; i++) {
        bufs[i] = g_gtmain_car_staging_buf_0 + i * 0x6000;
    }
    set_course_car_lighting();
    p = g_gtmain_race_prim_pool_0;
#if GT_LOCALE_WEST
    load_car_archive_header(p, 0x5000);
    q = p + 0x5000;
#else
    load_car_archive_header(p, 0x4000);
    q = p + 0x4000;
#endif
    load_car_models((CarModelLoadEntry *)g_gtmain_race_entries, g_gtmain_active_car_count, (void **)bufs, q);
    /* kept: keeps q live across call so GCC 2.7.2 preserves callee-saved register assignment. */
    __asm__("" : : "r"(q));
#if GT_LOCALE_WEST
    sync_replay_car_count_west();
#endif
    return 1;
}

static __inline__ unsigned short *palette_row_ptr(unsigned short (*row)[16])
{
    return *row;
}

void tint_car_palette(unsigned short *dst, unsigned short *src, unsigned char *color, unsigned short *mask)
{
    int r;
    int g;
    int b;
    int rgb;
    int alpha;
    int y;
    int x;
    unsigned short *d;
    unsigned short *s;
    int bits;
    int p;

    r = color[0] >> 3;
    g = color[1] >> 3;
    rgb = r | (g << 5);
    b = color[2] >> 3;
    rgb |= b << 10;
    alpha = color[3];
    alpha = alpha * 4096 / 100;
    for (y = 0; y < 16; y++) {
        d = palette_row_ptr(&((unsigned short (*)[16])dst)[y]);
        s = palette_row_ptr(&((unsigned short (*)[16])src)[y]);
        x = 0;
        bits = mask[y];
        for (; x < 16; x++) {
            int texel;

            texel = s[x];
            /* kept: anchors &s[x] address computation and texel load ordering in GCC 2.7.2 sched2. */
            __asm__ ("" : "=r"(texel) : "0"(texel), "r"(&s[x]));
            p = texel;
            if ((p & 0x7fff) != 0) {
                if (((bits >> x) & 1) == 0) {
                    p = blend_color16((unsigned short)p, (unsigned short)rgb, (short)alpha);
                }
                if ((unsigned short)p == 0) {
                    p |= 0x8000;
                }
            }
            d[x] = p;
        }
    }
}

struct ImageRect {
    short x, y, w, h;
};


void build_car_tinted_palettes(int course_index)
{
    int src[128];
    int dst[128];
    struct ImageRect rect[2];
    int i;
    unsigned char *colors;
    unsigned int y;
    int x;
    unsigned int location;

    if (g_gtmain_race_display_img_ready == 0) {
        g_gtmain_race_display_img_ready = 1;
        i = 0;
        colors = (unsigned char *)course_info_by_index(course_index);
        if (g_gtmain_active_car_count > 0) {
            do {
                location = g_gtmain_car_image_entries[i].location;
                rect[0].w = 64;
                rect[0].h = 4;
                x = (location & 63) << 4;
                y = location >> 6;
                rect[0].x = x;
                rect[0].y = y;
                StoreImage(rect, src);
                DrawSync(0);
                tint_car_palette(dst, src, colors + 12, g_gtmain_car_image_entries[i].data);
                rect[0].y = y;
                LoadImage(rect, dst);
                DrawSync(0);
                tint_car_palette(dst, src, colors + 8, g_gtmain_car_image_entries[i].data);
                rect[0].y = y + 4;
                LoadImage(rect, dst);
                DrawSync(0);
                tint_car_palette(dst, src, colors + 4, g_gtmain_car_image_entries[i].data);
                rect[0].y = y + 8;
                LoadImage(rect, dst);
                DrawSync(0);
                i++;
            } while (i < g_gtmain_active_car_count);
        }
    }
}
