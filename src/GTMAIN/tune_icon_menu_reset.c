#include "player_pad.h"
#include "tune_setting.h"
#include "gtmain_internal.h"
typedef struct {
    signed char sel_spr;
    signed char unsel_spr;
    signed char width;
} TuneIconMenuItem;

typedef struct {
    unsigned char f0;
    unsigned char f1;
    unsigned char after_tpage_padding[6];
    int w8;
    int wc;
} TuneIconSpriteInfo;

typedef struct {
    signed char count;
    signed char visible;
    signed char header_align_padding[2];
    TuneIconMenuItem *items;
    TuneIconSpriteInfo *sprites;
    signed char step_y;
    signed char cursor;
    signed char prev_cursor;
    signed char anim_dir;
    signed char anim_timer;
} TuneIconScrollMenu;

/* Puts a tune icon menu cursor back on its first icon. */
void tune_icon_menu_reset(int menu)
{
    TuneIconScrollMenu *m = (TuneIconScrollMenu *)menu;

    m->cursor = 0;
    m->prev_cursor = 0;
    m->anim_dir = 0;
}

int menu_step_cursor();



int tune_icon_menu_input(MenuCursor *menu, PadState *pad)
{
    int result;
    char cursor;
    unsigned short buttons;

    result = -1;
    cursor = menu->cursor;
    menu->prev_cursor = cursor;
    buttons = pad->trig;
    if (buttons & 0x6000) {
        result = cursor;
    } else if (buttons & 0x9000) {
        result = -2;
    } else {
        buttons |= pad->rep;
        menu->cursor = menu_step_cursor(buttons, cursor, menu->count, 0x10, 0x40, 0, 0);
    }
    return result;
}

int menu_palette_color_gtmain(int, int);
int menu_pulse_channel_gtmain(int, int);
void draw_arrow_up_gtmain(int, int, int, int);
void draw_arrow_down_gtmain(int, int, int, int);
void *add_tpage_prim(unsigned int *ot, unsigned short tpage);
void *add_sprite_prim();

void tune_icon_menu_draw(int ot, TuneIconScrollMenu *menu, int center_x, int top_y, int screen_state, int intensity, int focused)
{
    TuneIconSpriteInfo *sprites;
    int step_y;
    int cursor;
    int y;
    int col;
    int vis;
    int start;
    int end;
    int fade_in;
    int fade_out;
    int timer;
    int i;
    TuneIconMenuItem *item;
    TuneIconSpriteInfo *sp;
    int shade;
    int spr_idx;

    y = top_y;
    cursor = menu->cursor;
    step_y = menu->step_y;
    col = menu_palette_color_gtmain(2, intensity * blink_on);
    if (cursor != 0) {
        __asm__ ("" : "=r"(y) : "0"(y)); /* kept: preserves y register priority ahead of the arrow-draw branch */
        if (focused & 1) {
            draw_arrow_up_gtmain(ot, center_x, top_y - 8, col);
        }
    }
    start = menu->count - cursor;
    vis = menu->visible;
    if (start <= vis) {
        vis = start;
    } else if (focused != 0) {
        draw_arrow_down_gtmain(ot, center_x, top_y + step_y * vis + 8, col);
    }
    start = cursor;
    add_tpage_prim((unsigned int *)ot, 0x220);
    end = cursor + vis;
    shade = menu->prev_cursor;
    if (cursor != shade) {
        if (shade < cursor) {
            menu->anim_dir = 3;
        } else {
            menu->anim_dir = 4;
        }
        menu->anim_timer = 8;
    }
    fade_in = -1;
    fade_out = -1;
    if (menu->anim_dir != 0) {
        menu->anim_timer--;
        timer = menu->anim_timer;
        if (timer <= 0) {
            menu->anim_dir = 0;
            menu->anim_timer = 0;
        } else {
            switch (menu->anim_dir) {
            case 3:
                y -= (step_y * (8 - timer)) / 8;
                start--;
                fade_in = start;
                fade_out = start + menu->visible;
                break;
            case 4:
                y -= (step_y * timer) / 8;
                end++;
                if (end > menu->count) {
                    end = menu->count;
                }
                fade_out = start;
                fade_in = start + menu->visible;
                break;
            }
        }
    }
    item = &menu->items[start];
    sprites = menu->sprites;
    for (i = start; i < end; item++, i++) {
        shade = intensity >> 1;
        if (menu->anim_dir != 0) {
            if (i == fade_in) {
                shade = menu->anim_timer << 4;
            } else if (i == fade_out) {
                shade = 128 - (menu->anim_timer << 4);
            }
        }
        if (i == cursor) {
            vis = shade;
            if (focused != 0) {
                vis = menu_pulse_channel_gtmain(0, shade);
            }
            col = (vis & 0xff) | ((vis & 0xff) << 8) | ((vis & 0xff) << 16) | 0x01000000;
            spr_idx = item->sel_spr;
        } else {
            spr_idx = item->unsel_spr;
            col = (shade & 0xff) | ((shade & 0xff) << 8) | ((shade & 0xff) << 16) | 0x01000000;
        }
        sp = (TuneIconSpriteInfo *)((spr_idx * (int)sizeof(TuneIconSpriteInfo)) + (int)sprites);
        add_sprite_prim(ot, ((center_x - (item->width >> 1)) & 0xffff) | (y << 16),
                      sp->wc, sp->w8, col);
        add_tpage_prim((unsigned int *)ot, (signed char)(sp->f1 | 0x20) | 0x200);
        y += step_y;
    }
}

struct SetupItem {
    unsigned char flags;
    void *entry;
};

struct SetupPage {
    signed char count;
    signed char selected;
    unsigned char after_selected_padding[2];
    struct SetupItem *items;
    char *title, *col1, *col2;
    signed char select_count;
    unsigned char r, g, b;
};

/* Puts a setup page's cursor back on its first item: the page's `selected` byte (struct SetupPage,
   setup_page_select.c). */
void setup_page_reset(int page)
{
    ((struct SetupPage *)page)->selected = 0;
}

void menu_play_sfx_gtmain();


int setup_page_select(struct SetupPage *page, PadState *pad)
{
    struct SetupItem *items;
    unsigned short buttons;
    int result;
    int cancel;

    items = page->items;
    page->selected = menu_step_cursor(pad->trig | pad->rep, page->selected, page->select_count, 0x10, 0x40, 0, 1);
    buttons = pad->trig;
    result = -1;
    if (buttons & 0x6000) {
        if (items[page->selected].flags & 0x20) {
            menu_play_sfx_gtmain(6);
            cancel = buttons & 0x9000;
        } else {
            result = page->selected;
            cancel = buttons & 0x9000;
        }
    } else {
        cancel = buttons & 0x9000;
    }
    if (cancel) {
        result = -2;
    }
    return result;
}

int menu_gray_color();
int font_set_face();
int font_set_tint();

void setup_row_set_color(int flags, int level)
{
    int color;

    font_set_face(1);
    if (flags & 0x40) {
        color = menu_gray_color(level >> 2);
    } else if (flags & 0x20) {
        color = menu_gray_color(level >> 1);
    } else {
        color = menu_gray_color(level);
    }
    font_set_tint(color);
}

typedef union {
    struct { short left, top, right, bottom; } edges;
    int words[2];
} SetupCellRect;

typedef struct {
    const char *label;
    short value1, value2;
    signed char f8, f9;
} SetupPairRow;

int draw_spaced_text();
void tune_value_text_draw();
int draw_rect_outline();

int setup_row_pair_draw(int layer, SetupPairRow *row, int x, int y, int color, int alpha)
{
    SetupCellRect box, bounds;
    short middle, right, bottom;

    font_set_face(1);
    draw_spaced_text(layer, x + 3, y + 4, row->label, 0);
    middle = x + 112;
    bottom = y + 17;
    right = x + 176;

    bounds.edges.left = x;
    bounds.edges.top = y;
    bounds.edges.right = middle;
    bounds.edges.bottom = bottom;
    box = bounds;
    font_set_face(2);
    alpha >>= 1;
    font_set_tint(menu_gray_color(alpha));
    tune_value_text_draw(layer + 4, x + 148, y, row->value1, row->f8, row->f9, alpha, 2);
    tune_value_text_draw(layer + 4, x + 212, y, row->value2, row->f8, row->f9, alpha, 2);
    draw_rect_outline(layer, &box, color);

    bounds.edges.left = middle;
    bounds.edges.top = y;
    bounds.edges.right = right;
    bounds.edges.bottom = bottom;
    box = bounds;
    draw_rect_outline(layer, &box, color);

    bounds.edges.left = right;
    bounds.edges.top = y;
    bounds.edges.right = x + 239;
    bounds.edges.bottom = bottom;
    box = bounds;
    draw_rect_outline(layer, &box, color);
    return 17;
}

typedef union {
    struct { short left, top, right, bottom; } edges;
    int words[2];
} SetupRowBounds;

typedef struct {
    const char *label;
    short val;
    signed char f6;
    signed char f7;
} SetupSingleRow;


int setup_row_single_draw(int layer, SetupSingleRow *row, int x, int y, int color, int alpha)
{
    SetupRowBounds box;
    SetupRowBounds bounds;
    short right, bottom;
    int endpoint;
    int half_alpha = alpha;

    draw_spaced_text(layer, x + 2, y + 4, row->label, 0);
    endpoint = x + 112;
    right = endpoint;
    bottom = y + 16;
    font_set_face(2);
    half_alpha >>= 1;
    font_set_tint(menu_gray_color(half_alpha));
    tune_value_text_draw(layer + 4, x + 200, y, row->val, row->f6, row->f7, half_alpha, 2);

    bounds.edges.left = x;
    bounds.edges.top = y;
    bounds.edges.right = right;
    bounds.edges.bottom = bottom;
    box = bounds;
    draw_rect_outline(layer, &box, color);

    bounds.edges.left = right;
    bounds.edges.top = y;
    bounds.edges.right = x + 239;
    bounds.edges.bottom = bottom;
    box = bounds;
    draw_rect_outline(layer, &box, color);
    return 16;
}
