#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libpress.h>
#include "gtos_internal.h"

/* MDEC still pictures: a picture is VLC-decoded, then the MDEC decodes it in
   16-pixel 24-bit columns, each loaded into VRAM from the DecDCTout callback. */

static u_long *g_gtos_still_slice_buf;
static int g_gtos_still_slice_words;
static volatile int g_gtos_still_slices_remaining;
static RECT g_gtos_still_upload_rect;

static void load_image_slice(void)
{
    LoadImage(&g_gtos_still_upload_rect, g_gtos_still_slice_buf);
    g_gtos_still_upload_rect.x += 24;
    DrawSync(0);
    g_gtos_still_slices_remaining = g_gtos_still_slices_remaining - 1;
    if (g_gtos_still_slices_remaining != 0) {
        DecDCTout(g_gtos_still_slice_buf, g_gtos_still_slice_words);
    }
}

void decode_image(u_short *data, RECT *rect)
{
    u_long *rl;
    int height;
    u_short y;
    u_long slice[5760];

    rl = (u_long *)g_gtos_mdec_still_rl_buf;
    g_gtos_still_slice_buf = slice;
    height = (rect->h + 15) & ~15;
    g_gtos_still_slices_remaining = (rect->w + 15) >> 4;
    g_gtos_still_upload_rect.x = rect->x;
    y = rect->y;
    g_gtos_still_upload_rect.w = 24;
    g_gtos_still_upload_rect.y = y;
    g_gtos_still_slice_words = height * 12;
    g_gtos_still_upload_rect.h = rect->h;
    mdec_vlc_decode(data, rl);
    DecDCTReset(1);
    DecDCToutCallback(load_image_slice);
    DecDCTin(rl, 1);
    DecDCTout(g_gtos_still_slice_buf, g_gtos_still_slice_words);
    do {
    } while (g_gtos_still_slices_remaining != 0);
    DecDCToutCallback(0);
}

extern int g_gtos_title_btn_vram_rects_y_jp;
void decode_image(u_short *data, RECT *rect);

#if defined(VERSION_US) || defined(VERSION_EU)

#ifdef VERSION_US
#define TITLE_TILES g_gtos_title_tile_map_us
#define TITLE_RECTS g_gtos_title_btn_vram_rects_us
#define TITLE_LANGUAGE g_gtos_us_selected_language
#else
#define TITLE_TILES g_gtos_title_tile_map_eu
#define TITLE_RECTS g_gtos_title_btn_vram_rects_eu
#define TITLE_LANGUAGE g_gtos_eu_selected_language
#endif

struct TitleEntry {
    int offset;
    int tail_reserved[2];
};

unsigned char TITLE_TILES[4 * 2 * 6] = {
#ifdef VERSION_EU
    14, 14, 14, 14, 14, 14,
    17, 17, 17, 17, 17, 17,
    18, 22, 19, 20, 22, 21,
    23, 27, 24, 25, 27, 26,
    29, 29, 29, 29, 29, 29,
    31, 31, 31, 31, 31, 31,
    35, 35, 35, 32, 33, 34,
    39, 39, 39, 36, 37, 38,
#else
    12, 12, 12, 12, 12, 12,
    15, 15, 15, 15, 15, 15,
    18, 22, 19, 20, 22, 21,
    23, 27, 24, 25, 27, 26,
    28, 28, 28, 28, 28, 28,
    30, 30, 30, 30, 30, 30,
    35, 35, 35, 32, 33, 34,
    39, 39, 39, 36, 37, 38,
#endif
};
#ifdef VERSION_US
asm("\t.globl\tg_gtos_title_tile_map_upper_us\ng_gtos_title_tile_map_upper_us = g_gtos_title_tile_map_us + 6\n");
#else
asm("\t.globl\tg_gtos_title_tile_map_upper_eu\ng_gtos_title_tile_map_upper_eu = g_gtos_title_tile_map_eu + 6\n");
#endif
extern unsigned char TITLE_LANGUAGE;
RECT TITLE_RECTS[4] = {
    { 168, 336, 336, 40 },
    { 504, 336, 336, 40 },
    { 168, 376, 336, 40 },
    { 504, 376, 336, 40 },
};
#ifdef VERSION_US
asm("\t.globl\tg_gtos_title_btn_vram_rects_jp\ng_gtos_title_btn_vram_rects_jp = g_gtos_title_btn_vram_rects_us\n");
#else
asm("\t.globl\tg_gtos_title_btn_vram_rects_jp\ng_gtos_title_btn_vram_rects_jp = g_gtos_title_btn_vram_rects_eu\n");
#endif
int cd_load_file_retry(char *, int, int, int);
#endif

void title_load_graphics(void)
{
#if defined(VERSION_US) || defined(VERSION_EU)
#ifdef VERSION_US
    extern unsigned char g_gtos_title_tile_map_upper_us[];
#else
    extern unsigned char g_gtos_title_tile_map_upper_eu[];
#endif
    struct TitleHeader {
        int lead_reserved[4];
        struct TitleEntry entry[40];
    };
    RECT rect;
    int i;
    char *archive;
    int images;
    unsigned char *upper;
    unsigned char *lower;

#ifdef VERSION_US
    archive = (char *)cd_load_file_retry("title.dat", (int)(g_gtos_us_shared_scratch_buf + 0x40000), 0, 0);
#else
    archive = (char *)cd_load_file_retry("title.dat", (int)(g_gtos_eu_shared_scratch_buf + 0x40000), 0, 0);
#endif
    i = 0;
    do {
        rect.x = (i & 3) * 240;
        rect.y = ((i >> 2) & 3) * 160;
        rect.w = 160;
        rect.h = 160;
        decode_image((u_short *)(archive + ((struct TitleHeader *)archive)->entry[i].offset), &rect);
    } while (++i < 12);

    i = 0;
#ifdef VERSION_US
    upper = g_gtos_title_tile_map_upper_us;
#else
    upper = g_gtos_title_tile_map_upper_eu;
#endif
#ifdef VERSION_US
    images = (int)g_gtos_us_shared_scratch_buf;
#else
    images = (int)g_gtos_eu_shared_scratch_buf;
#endif
    lower = TITLE_TILES;
    do {
        RECT *tile;
        int units, blocks;
        int frame;

        rect.x = TITLE_RECTS[i].x;
        rect.y = TITLE_RECTS[i].y;
        rect.w = 224;
        rect.h = 40;
        frame = (upper + ((i << 2) + (i << 1)) * 2)[TITLE_LANGUAGE];
        decode_image((u_short *)(archive + ((struct TitleHeader *)archive)->entry[frame].offset), &rect);
        tile = &TITLE_RECTS[i];
        StoreImage(tile, (u_long *)((i + 4) * 27840 + images));
        DrawSync(0);
        frame = (lower + i * 12)[TITLE_LANGUAGE];
        decode_image((u_short *)(archive + ((struct TitleHeader *)archive)->entry[frame].offset), &rect);
        /* Each 27840-byte slot spans 29 * 15 blocks of 64 bytes. */
        units = i * 29;
        blocks = units << 4;
        blocks -= units;
        StoreImage(tile, (u_long *)((blocks << 6) + images));
        DrawSync(0);
    } while (++i < 4);
#else
    int idx;
    int tile_size;
    int bg_frames;
    short rect[4];
    int btn_w;
    int btn_rects;
    int scratch_buf;
    int btn_h;
    int btn_frames;
    int tile_rect;
    int rect_off;
    int slot_mul;
    unsigned short rect_y;

    idx = 0;
    tile_size = 160;
    bg_frames = (int)k_gtos_title_bg_frame_ptrs_jp;
    do {
        rect[0] = (idx & 3) * 240;
        rect[1] = ((idx >> 2) & 3) * 160;
        rect[2] = tile_size;
        rect[3] = tile_size;
        decode_image(((int *)bg_frames)[idx], (int)&rect);
    } while (++idx < 12);

    idx = 0;
    btn_rects = (int)g_gtos_title_btn_vram_rects_jp;
    scratch_buf = (int)g_gtos_jp_shared_scratch_buf;
    btn_w = 0xe0;
    btn_h = 0x28;
    btn_frames = (int)k_gtos_title_btn_frame_ptrs_jp;
    do {
        rect_off = idx * 8;
        tile_rect = rect_off + btn_rects;
        slot_mul = rect_off - idx;
        StoreImage((RECT *)tile_rect, (u_long *)((((slot_mul << 4) - slot_mul) << 8) + scratch_buf));
        DrawSync(0);
        rect[0] = *(short *)((int)g_gtos_title_btn_vram_rects_jp + rect_off);
        rect_y = *(unsigned short *)((int)&g_gtos_title_btn_vram_rects_y_jp + rect_off);
        rect[2] = btn_w;
        rect[3] = btn_h;
        rect[1] = rect_y;
        decode_image(*(int *)((idx << 2) + btn_frames), (int)&rect);
        StoreImage((RECT *)tile_rect, (u_long *)((idx + 4) * 26880 + scratch_buf));
        DrawSync(0);
    } while (++idx < 4);
#endif
}
