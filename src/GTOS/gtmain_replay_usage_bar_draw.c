#include "gt_crt.h"

typedef struct {
    char name[34];
    unsigned short sectors;
    char metadata[16];
} ReplayUsageEntry;

typedef struct {
    unsigned char count;
    unsigned char pad;
    unsigned short used_sectors;
    unsigned short total_sectors;
    unsigned short reserved;
    ReplayUsageEntry items[1];
} ReplayUsage;

typedef union {
    struct { short left, top, right, bottom; } edge;
    unsigned int words[2];
} UsageBox;

extern char *g_gtmain_mc_replay_header_ptr;
extern short g_gtmain_replay_need_sectors;
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_mc_need_sector_fmt[];
extern char g_gtmain_str_mc_sector_free_fmt[];
#define NEED_FORMAT g_gtmain_str_mc_need_sector_fmt
#define FREE_FORMAT g_gtmain_str_mc_sector_free_fmt
#else
extern char k_gtmain_jp_mc_need_sector_fmt[];
extern char k_gtmain_jp_mc_files_free_sector_fmt[];
#define NEED_FORMAT k_gtmain_jp_mc_need_sector_fmt
#define FREE_FORMAT k_gtmain_jp_mc_files_free_sector_fmt
#endif

extern int menu_palette_color(int index, int level);
extern int menu_gray_color(int level);
extern void font_set_mode(int mode);
extern void font_set_tint(unsigned int rgb);
extern void font_set_face(int font);
extern int font_string_width(int font, char *s);
extern int font_print_string(int ot, int x, int y, int text);
extern void *draw_rect_poly(unsigned int *ot, unsigned int *rect, unsigned int color);
extern void *add_tpage_prim(unsigned int *ot, unsigned short tpage);
extern void *draw_rect_outline(void *ot, const void *rect, unsigned int color);

enum {
    REPLAY_USAGE_FONT_8PX = 1
};

void gtmain_replay_usage_bar_draw(unsigned int *ot, int x, int y, int alpha, int index, int saving)
{
    UsageBox rect;
    char text[256];
    UsageBox box;
    ReplayUsage *list = (ReplayUsage *)g_gtmain_mc_replay_header_ptr;
    int used = list->used_sectors;
    int total = list->total_sectors;
    int width = used * 288 / total;
    int count = list->count;
    int first, last;
    int left, right;
    int p, q;

    font_set_mode(0);
    font_set_tint(menu_palette_color(6, (alpha >> 1) - (alpha >> 3)));
    font_set_face(REPLAY_USAGE_FONT_8PX);
    if (saving) {
        int need_width;
        crt_sprintf_gtos_alias(text, NEED_FORMAT, g_gtmain_replay_need_sectors);
        need_width = font_string_width(REPLAY_USAGE_FONT_8PX, text);
        need_width -= 136;
        font_print_string((int)ot, x - need_width, y, (int)text);
    }
    crt_sprintf_gtos_alias(text, FREE_FORMAT, count, total - used, total);
    font_print_string((int)ot, x - (font_string_width(REPLAY_USAGE_FONT_8PX, text) >> 1), y + 9, (int)text);

    if (saving) {
        if (index >= count)
            first = used;
        else
            first = used - list->items[index].sectors;
        last = first + g_gtmain_replay_need_sectors;
        if (last <= total) {
            left = first * 288 / total;
            right = last * 288 / total;
            if (index <= count) {
                int offset;
                q = y + 19;
                offset = left - 144;
                p = (x + offset) + (right - left) - 1;
                first = x + offset;
                last = y + 20;
                box.edge.left = first; box.edge.top = q; box.edge.right = p; box.edge.bottom = last;
                rect = box;
                draw_rect_poly(ot, rect.words, ((alpha << 7) & 0xff00) | ((alpha & 0xff) << 16) | 0x02000000);
            }
        }
    }
    add_tpage_prim(ot, 544);
    if (index < count) {
        last = used;
        right = last * 288 / total;
        first = last - list->items[index].sectors;
        left = first * 288 / total;
        if (index <= count) {
            int offset;
            q = y + 19;
            offset = left - 144;
            p = (x + offset) + (right - left) - 1;
            first = x + offset;
            last = y + 20;
            box.edge.left = first; box.edge.top = q; box.edge.right = p; box.edge.bottom = last;
            rect = box;
            draw_rect_poly(ot, rect.words, 0x02000000);
            add_tpage_prim(ot, 512);
        }
    }
    if (width > 0) {
        last = x - 144; q = y + 19; p = width + x - 145; first = y + 20;
        box.edge.left = last; box.edge.top = q; box.edge.right = p; box.edge.bottom = first;
        rect = box;
        draw_rect_poly(ot, rect.words, menu_palette_color(4, alpha));
    }
    p = x - 145; first = y + 18; last = x + 144; q = y + 21;
    box.edge.left = p; box.edge.top = first; box.edge.right = last; box.edge.bottom = q;
    rect = box;
    draw_rect_outline(ot, rect.words, menu_gray_color(alpha >> 2));
    draw_rect_poly(ot, rect.words, menu_gray_color(1));
    add_tpage_prim(ot, 544);
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
const char replay_missing_car[4] = "...";
#endif
