#include <sys/types.h>
#include <libcd.h>
#include <libspu.h>
#include "credits.h"
#include "gt_crt.h"
#include "gtos_state.h"
#include "ot_layer.h"
#include "screen_rect.h"
#include "system_dat_def.h"
#include "gtend_internal.h"

/* Starts the credits roll at its top, with no fade and the hold after the last
   line set to its full length. */


void credits_reset(void)
{
    credits_scroll = 0;
    credits_phase = CREDITS_SCROLL;
    credits_first = 0;
    credits_fade = 0;
#if defined(VERSION_EU)
    credits_hold = 75;
#elif defined(VERSION_US)
    credits_hold = 90;
#else
    credits_hold = 150;
#endif
}

/* Draws the credits lines now on screen, each in its type's colour, the colours
   dimming as the ending fades out. */

enum {
    CREDIT_ITEM_HEADING = 0,
    CREDIT_ITEM_ROLE = 1,
    CREDIT_ITEM_PERSON = 2,
    CREDIT_ITEM_SUBITEM = 3,
    CREDIT_ITEM_TITLE_LARGE_RIGHT = 4,
    CREDIT_ITEM_TITLE_SMALL_RIGHT = 5,
    CREDIT_ITEM_TITLE_LARGE_CENTER = 6,
    CREDIT_ITEM_TITLE_SMALL_CENTER = 7,
    CREDIT_ITEM_SPACER = 8,
    CREDIT_ITEM_END = 9
};

extern CreditItem credit_items[];
extern int g_gtend_credits_color_titles;
extern int g_gtend_credits_color_heading;
extern int g_gtend_credits_color_person;
extern int g_gtend_credits_color_role;
extern int g_gtend_credits_color_subitem;
#define RGB(r,g,b) (((r)&0xff) | (((g)&0xff)<<8) | (((b)&0xff)<<16))

void credits_draw_text(OtLayer *layer)
{
    unsigned long *ot = layer->ot;
    int v = 128 - credits_fade;
    int lo, hi;

    if (v < 0) {
        v = 0;
    }
    lo = (v * 48) / 128;
    hi = (v * 80) / 128;
    g_gtend_credits_color_titles = RGB(hi, hi, hi);
    g_gtend_credits_color_heading = RGB(hi, lo, lo);
    g_gtend_credits_color_person = RGB(hi, hi, hi);
    g_gtend_credits_color_role = RGB(lo, lo, hi);
    g_gtend_credits_color_subitem = RGB(hi, hi, hi);
    while (credit_items[credits_first].y < credits_scroll - 510) {
        credits_first++;
    }
    for (v = credits_first; v < g_gtend_credits_item_count; v++) {
        int y;
        font_select(credit_items[v].font);
        {
            int top = credits_scroll - 480;
            y = credit_items[v].y - top;
        }
        if (y >= 481) {
            break;
        }
        switch (credit_items[v].type) {
        case CREDIT_ITEM_HEADING: font_set_color(g_gtend_credits_color_heading); break;
        case CREDIT_ITEM_ROLE: font_set_color(g_gtend_credits_color_role); break;
        case CREDIT_ITEM_PERSON: font_set_color(g_gtend_credits_color_person); break;
        case CREDIT_ITEM_SUBITEM: font_set_color(g_gtend_credits_color_subitem); break;
        case CREDIT_ITEM_TITLE_LARGE_RIGHT:
        case CREDIT_ITEM_TITLE_SMALL_RIGHT:
        case CREDIT_ITEM_TITLE_LARGE_CENTER:
        case CREDIT_ITEM_TITLE_SMALL_CENTER:
            font_set_color(g_gtend_credits_color_titles);
            break;
        case CREDIT_ITEM_SPACER:
        case CREDIT_ITEM_END:
            break;
        }
        font_draw_string(ot, credit_items[v].x, y, credit_items[v].str);
    }
}

/* Draws a black box behind each credits line on screen and scrolls the roll; once
   the last line is up it holds, then fades the ending out. */


void credits_roll(OtLayer *layer)
{
    int i;
    unsigned long *ot;
    int y;
    ScreenRect r;
    ot = layer->ot;
    i = (credits_first <= 0) ? 0 : credits_first - 1;
    for (; i < g_gtend_credits_item_count; i++) {
        int sy = credits_scroll;
        y = credit_items[i].y - sy + 484;
        if (y >= 481) {
            break;
        }
        {
            ScreenRect item_box;
            item_box.x0 = credit_items[i].x;
            item_box.y0 = y;
            item_box.x1 = credit_items[i].x + credit_items[i].w - 1;
            item_box.y1 = y + credit_items[i].h - 1;
            r = item_box;
        }
        add_flat_rect(ot, &r, 0);
    }
    if (credits_scroll < g_gtend_credits_total_height + 240) {
        credits_scroll += 2;
    } else {
        switch (credits_phase) {
        case CREDITS_SCROLL:
            credits_phase = CREDITS_HOLD;
#ifdef VERSION_EU
            credits_hold = 75;
#elif defined(VERSION_US)
            credits_hold = 90;
#else
            credits_hold = 150;
#endif
            break;
        case CREDITS_HOLD:
            if (--credits_hold == 0) {
                credits_phase = CREDITS_FADE;
            }
            break;
        }
    }
    if (credits_phase == CREDITS_FADE) {
#ifdef VERSION_EU
        if (credits_fade < 250) {
#else
        if (credits_fade < 300) {
#endif
            credits_fade += 3;
        }
    }
}

int credits_remaining_scroll(void)
{
    int cur = credits_scroll - 240;
    int v = g_gtend_credits_total_height - cur;

    if (v < 0) {
        v = 0;
    }
    return v;
}
#undef RGB

void spu_set_transfer_mode(int mode);

/* Reads the persistent game state block from SPU RAM and reinitializes it if invalid. */
void gtosInit(GtosSpuState *state)
{
    int edc;

    spu_set_transfer_addr(0x2000);
    spu_set_transfer_mode(SPU_TRANSFER_BY_DMA);
    SpuRead((unsigned char *)state, sizeof(*state));
    SpuIsTransferCompleted(SPU_TRANSFER_WAIT);
    edc = gtos_state_checksum(state, (unsigned long)&((GtosSpuState *)0)->checksum);
    if (state->magic != GTOS_STATE_MAGIC || state->checksum != edc) {
        crt_memset(state, 0, sizeof(*state));
        state->magic = GTOS_STATE_MAGIC;
    }
}

/* Load system.dat ("@(#)GTENV") into buf and point its table slots at the
   packed tables that follow the header, each starting 4-byte aligned. */

int cd_file_load_retry(char *name, int buf, unsigned int src_len, unsigned int out_len);
char *skip_len8_records(char *p, int count);
char *skip_len8_u16_records(char *p, int count);

int system_dat_load(char *path, void *buf, int size)
{
    SystemDat *s;
    char *p;
    int course_count, car_count, extra_count, music_count, movie_count;

    s = cd_file_load_retry(path, (int)buf, size, 0);
    p = (void *)(((unsigned int)(s + 1) + 3) & -4);

    course_count = s->course_count;
    s->course_codes = p;
    p = (void *)(((unsigned int)skip_len8_records(p, course_count) + 3) & -4);
    s->course_info = p;
    p = (void *)(((unsigned int)(p + course_count * 16) + 3) & -4);
    s->course_names = p;
    car_count = s->car_count;
    p = (void *)(((unsigned int)skip_len8_records(p, course_count) + 3) & -4);

    s->car_codes = p;
    p = (void *)(((unsigned int)(p + (car_count * 6 + 32)) + 3) & -4);
    s->car_colors = p;
    p = (void *)(((unsigned int)skip_len8_u16_records(p, car_count) + 3) & -4);
    s->car_names = p;
    extra_count = s->arcade_car_count;
    p = (void *)(((unsigned int)skip_len8_records(p, car_count) + 3) & -4);

    s->arcade_cars = p;
    p = (void *)(((unsigned int)(p + extra_count * 2) + 3) & -4);

    music_count = s->music_count;
    s->music_codes = p;
    p = (void *)(((unsigned int)skip_len8_records(p, music_count) + 3) & -4);
    s->music_tracks = p;
    p = (void *)(((unsigned int)(p + music_count * 8) + 3) & -4);
    s->music_titles = p;
    movie_count = s->movie_count;
    p = (void *)(((unsigned int)skip_len8_records(p, music_count) + 3) & -4);

    s->movie_clips = (MovieClip *)p;
    p = (void *)(((unsigned int)(p + movie_count * (int)sizeof(MovieClip)) + 3) & -4);
    s->env_strings = p;

    return 1;
}

int cd_find_file(char *name, CdlFILE *file);

void stream_dat_locate(void)
{
    int cd_file[6];

    do {
    } while (cd_find_file("stream.dat", (CdlFILE *)&cd_file) != 0);
    g_gtend_stream_dat_lba = CdPosToInt((CdlLOC *)&cd_file);
}

/* Point the movie stream at clip `movie` of STREAM.DAT, using system.dat's table
   of (sector_offset, sector_count) pairs. */

void stream_dat_select_movie(int movie)
{
    MovieClip *clip;

    /* kept: offset + base integer add keeps clip in $a0 */
    clip = (MovieClip *)(movie * (int)sizeof(MovieClip) + (int)((SystemDat *)g_system_dat_buf)->movie_clips);
    movie_set_sectors(clip->sector_offset + g_gtend_stream_dat_lba, clip->sector_count);
}

extern int g_gtend_music_file_lba;

void music_file_locate(void)
{
    int cd_file[6];

    spu_set_cd_enable(1);
    if (system_dat_music_count_gtend() != 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
        do {
        } while (cd_find_file((char *)get_music_file_path_gtend(), (CdlFILE *)&cd_file) != 0);
        g_gtend_music_file_lba = CdPosToInt((CdlLOC *)&cd_file);
#else
        char *music_path = (char *)get_music_file_path_gtend();
        if (cd_find_file(music_path, (CdlFILE *)&cd_file) == 0) {
            g_gtend_music_file_lba = CdPosToInt((CdlLOC *)&cd_file);
        }
#endif
    }
}

/* Load a disc file as cd_file_load does, retrying until it loads or fails for want
   of memory (errno 12). */


int cd_file_load_retry(char *name, int buf, unsigned int src_len, unsigned int out_len)
{
    int image;

    for (;;) {
        image = cd_file_load(name, buf, src_len, out_len);
        if (image != 0 || errno == 12) {
            break;
        }
        cd_retry_hook_noop();
    }
    return image;
}
