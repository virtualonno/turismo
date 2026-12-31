#include "gt_config.h"
#include "gt_ui_manifests.h"
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libpress.h>
#include "../gtos_internal.h"
#include "../gtos_data_externs.h"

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

static void decode_image(u_short *data, RECT *rect)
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

static void decode_image(u_short *data, RECT *rect);

#if GT_LOCALE_WEST

#if GT_LOCALE_US
#define TITLE_TILES g_gtos_title_tile_map_us
#define TITLE_RECTS g_gtos_title_btn_vram_rects_us
#define TITLE_LANGUAGE g_gtos_us_selected_language
#define TITLE_SCRATCH g_gtos_us_shared_scratch_buf
asm("\t.globl\tg_gtos_title_btn_vram_rects_jp\ng_gtos_title_btn_vram_rects_jp = g_gtos_title_btn_vram_rects_us\n");
#else
#define TITLE_TILES g_gtos_title_tile_map_eu
#define TITLE_RECTS g_gtos_title_btn_vram_rects_eu
#define TITLE_LANGUAGE g_gtos_eu_selected_language
#define TITLE_SCRATCH g_gtos_eu_shared_scratch_buf
asm("\t.globl\tg_gtos_title_btn_vram_rects_jp\ng_gtos_title_btn_vram_rects_jp = g_gtos_title_btn_vram_rects_eu\n");
#endif

struct TitleEntry {
    int offset;
    unsigned char pad_0[8];
};

unsigned char TITLE_TILES[8][6] = TITLE_TILES_WEST_INIT;
RECT TITLE_RECTS[4] = {
    { 168, 336, 336, 40 },
    { 504, 336, 336, 40 },
    { 168, 376, 336, 40 },
    { 504, 376, 336, 40 },
};
#endif

void title_load_graphics(void)
{
#if GT_LOCALE_WEST
    struct TitleHeader {
        unsigned char pad_1[16];
        struct TitleEntry entry[40];
    };
    RECT rect;
    int i;
    char *archive;

    archive = (char *)cd_load_file_retry("title.dat", TITLE_SCRATCH + 0x40000, 0, 0);
    i = 0;
    do {
        rect.x = (i & 3) * 240;
        rect.y = ((i >> 2) & 3) * 160;
        rect.w = 160;
        rect.h = 160;
        decode_image((u_short *)(archive + ((struct TitleHeader *)archive)->entry[i].offset), &rect);
    } while (++i < 12);

    i = 0;
    do {
        RECT *tile;
        int units, blocks;
        int frame;

        rect.x = TITLE_RECTS[i].x;
        rect.y = TITLE_RECTS[i].y;
        rect.w = 224;
        rect.h = 40;
        frame = TITLE_TILES[i * 2 + 1][TITLE_LANGUAGE];
        decode_image((u_short *)(archive + ((struct TitleHeader *)archive)->entry[frame].offset), &rect);
        tile = &TITLE_RECTS[i];
        StoreImage(tile, (u_long *)((char *)TITLE_SCRATCH + (i + 4) * 27840));
        DrawSync(0);
        frame = TITLE_TILES[i * 2][TITLE_LANGUAGE];
        decode_image((u_short *)(archive + ((struct TitleHeader *)archive)->entry[frame].offset), &rect);
        /* Each 27840-byte slot spans 29 * 15 blocks of 64 bytes. */
        units = i * 29;
        blocks = units << 4;
        blocks -= units;
        StoreImage(tile, (u_long *)((char *)TITLE_SCRATCH + (blocks << 6)));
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
        rect[0] = g_gtos_title_btn_vram_rects_jp[idx][0];
        rect_y = (unsigned short)g_gtos_title_btn_vram_rects_jp[idx][1];
        rect[2] = btn_w;
        rect[3] = btn_h;
        rect[1] = rect_y;
        decode_image(((int *)btn_frames)[idx], (int)&rect);
        StoreImage((RECT *)tile_rect, (u_long *)((idx + 4) * 26880 + scratch_buf));
        DrawSync(0);
    } while (++idx < 4);
#endif
}
