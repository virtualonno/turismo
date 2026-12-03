#include "player_pad.h"
#include "tune_setting.h"
#include "setup_page.h"
#include "gtmain_internal.h"
#include "setup_row_bounds.h"
#include "race_font.h"
#include "box.h"
#include "menu_pulse.h"

/* Puts a tune icon menu cursor back on its first icon. */
void tune_icon_menu_reset(TuneIconScrollMenu *menu)
{
    menu->cursor = 0;
    menu->prev_cursor = 0;
    menu->anim_dir = TUNE_ICON_ANIM_NONE;
}

int menu_step_cursor(unsigned short buttons, int value, int count, int dec_mask, int inc_mask, int sound, int wrap);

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

int menu_palette_color(int index, int level);
int menu_pulse_channel_gtmain(int channel, int scale);
void draw_arrow_up(int ot, int x, int y, int color);
void draw_arrow_down(int ot, int x, int y, int color);
void *add_tpage_prim(unsigned int *ot, unsigned short tpage);
void *add_sprite_prim(unsigned int *ot, unsigned int xy0, unsigned int uv0, unsigned int wh, unsigned int rgb0);

void tune_icon_menu_draw(int ot, TuneIconScrollMenu *menu, int center_x, int top_y, int screen_state, int intensity, int focused)
{
    TuneMenuSpriteInfo *sprites;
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
    TuneMenuSpriteInfo *sp;
    int shade;
    int spr_idx;

    y = top_y;
    cursor = menu->cursor;
    step_y = menu->step_y;
    col = menu_palette_color(2, intensity * blink_on);
    if (cursor != 0) {
        __asm__ ("" : "=r"(y) : "0"(y)); /* kept: preserves y register priority ahead of the arrow-draw branch */
        if (focused & 1) {
            draw_arrow_up(ot, center_x, top_y - 8, col);
        }
    }
    start = menu->count - cursor;
    vis = menu->visible;
    if (start <= vis) {
        vis = start;
    } else if (focused != 0) {
        draw_arrow_down(ot, center_x, top_y + step_y * vis + 8, col);
    }
    start = cursor;
    add_tpage_prim((unsigned int *)ot, 0x220);
    end = cursor + vis;
    shade = menu->prev_cursor;
    if (cursor != shade) {
        if (shade < cursor) {
            menu->anim_dir = TUNE_ICON_ANIM_DOWN;
        } else {
            menu->anim_dir = TUNE_ICON_ANIM_UP;
        }
        menu->anim_timer = 8;
    }
    fade_in = -1;
    fade_out = -1;
    if (menu->anim_dir != TUNE_ICON_ANIM_NONE) {
        menu->anim_timer--;
        timer = menu->anim_timer;
        if (timer <= 0) {
            menu->anim_dir = TUNE_ICON_ANIM_NONE;
            menu->anim_timer = 0;
        } else {
            switch (menu->anim_dir) {
            case TUNE_ICON_ANIM_DOWN:
                y -= (step_y * (8 - timer)) / 8;
                start--;
                fade_in = start;
                fade_out = start + menu->visible;
                break;
            case TUNE_ICON_ANIM_UP:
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
        if (menu->anim_dir != TUNE_ICON_ANIM_NONE) {
            if (i == fade_in) {
                shade = menu->anim_timer << 4;
            } else if (i == fade_out) {
                shade = 128 - (menu->anim_timer << 4);
            }
        }
        if (i == cursor) {
            vis = shade;
            if (focused != 0) {
                vis = menu_pulse_channel_gtmain(PULSE_CH_R, shade);
            }
            col = (vis & 0xff) | ((vis & 0xff) << 8) | ((vis & 0xff) << 16) | 0x01000000;
            spr_idx = item->sel_spr;
        } else {
            spr_idx = item->unsel_spr;
            col = (shade & 0xff) | ((shade & 0xff) << 8) | ((shade & 0xff) << 16) | 0x01000000;
        }
        sp = (TuneMenuSpriteInfo *)((spr_idx * (int)sizeof(TuneMenuSpriteInfo)) + (int)sprites);
        add_sprite_prim((unsigned int *)ot, ((center_x - (item->width >> 1)) & 0xffff) | (y << 16),
                      sp->wc, sp->w8, col);
        add_tpage_prim((unsigned int *)ot, (signed char)(sp->f1 | 0x20) | 0x200);
        y += step_y;
    }
}

/* Puts a setup page's cursor back on its first item: the page's `selected` byte. */
void setup_page_reset(struct SetupPage *page)
{
    page->selected = 0;
}

void menu_play_sfx(int sfx_id);

int setup_page_select(struct SetupPage *page, PadState *pad)
{
    struct ScrollMenuItem *items;
    unsigned short buttons;
    int result;
    int cancel;

    items = page->items;
    page->selected = menu_step_cursor(pad->trig | pad->rep, page->selected, page->select_count, 0x10, 0x40, 0, 1);
    buttons = pad->trig;
    result = -1;
    if (buttons & 0x6000) {
        if (items[page->selected].flags & 0x20) {
            menu_play_sfx(6);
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

int menu_gray_color(int level);
void font_set_face(int font);
void font_set_tint(unsigned int rgb);

void setup_row_set_color(int flags, int level)
{
    int color;

    font_set_face(RACE_FONT_8);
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

int draw_spaced_text(int ot, int x, int y, int text, int spacing);
void tune_value_text_draw(unsigned int *ot, int x, int y, int value, int places, int icon, int shade, int align);
void *draw_rect_outline(void *ot, const void *rect, unsigned int color);

int setup_row_pair_draw(int layer, SetupPairRow *row, int x, int y, int color, int alpha)
{
    SetupCellRect box, bounds;
    short middle, right, bottom;

    font_set_face(RACE_FONT_8);
    draw_spaced_text(layer, x + 3, y + 4, row->label, 0);
    middle = x + 112;
    bottom = y + 17;
    right = x + 176;

    bounds.edges.left = x;
    bounds.edges.top = y;
    bounds.edges.right = middle;
    bounds.edges.bottom = bottom;
    box = bounds;
    font_set_face(RACE_FONT_12);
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
    font_set_face(RACE_FONT_12);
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

enum {
    SETUP_ROW_PAIR = 0,
    SETUP_ROW_SINGLE = 1,
    SETUP_ROW_GEARS = 2,
    SETUP_ROW_TEXT = 3
};

typedef struct {
    const char *label;
    signed char count;
    const char *names[8];
    short values[8];
} SetupGearRatioRow;

void font_draw_mono_string(int ot, int x, int y, char *s);

static inline void set_bounds(SetupRowBounds *b, short left, short top, short right, short bottom)
{
    b->edges.left = left;
    b->edges.top = top;
    b->edges.right = right;
    b->edges.bottom = bottom;
}

int setup_row_gears_draw(int layer, SetupGearRatioRow *row, int x, int y, int color, int alpha)
{
    SetupRowBounds box, bounds;
    /* preserves original stack frame size */
    SetupRowBounds unused;
    int count = row->count;
    int i;
    int row_y;
    short right, top, bottom;

    draw_spaced_text(layer, x + 2, y + 4, row->label, 0);
    row_y = y + 2;
    i = 0;
    alpha >>= 1;
    font_set_tint(menu_gray_color(alpha));
    if (count > 0) {
        int number_alpha = alpha;
        const char *names = (const char *)row;
        const char *values = (const char *)row;
        do {
            int three = 3;
            int one = 1;
            font_draw_mono_string(layer, x + 120, row_y, *(const char *const *)(names + (int)&((SetupGearRatioRow *)0)->names));
            tune_value_text_draw(layer, x + 168, row_y, *(const short *)(values + (int)&((SetupGearRatioRow *)0)->values), three, TUNE_UNIT_NONE, number_alpha, one);
            row_y += 8;
            names += sizeof(row->names[0]);
            values += sizeof(row->values[0]);
            i++;
        } while (i < count);
    }
    row_y = count * 8 + 4;
    right = x + 112;
    bottom = y + row_y;
    top = y;
    set_bounds(&bounds, x, top, right, bottom);
    box = bounds;
    draw_rect_outline(layer, &box, color);
    set_bounds(&bounds, right, top, x + 239, bottom);
    box = bounds;
    draw_rect_outline(layer, &box, color);
    return row_y;
}

int font_text_width_spaced(int face, char *text, int spacing);

static int setup_row_text_draw(int layer, const char **text, int x, int y, int color)
{
    Box box;
    Box bounds;
    short right, bottom;
    int offset;
    int endpoint;

    font_set_face(RACE_FONT_8);
    draw_spaced_text(layer, x + 2, y + 4, text[0], 0);
    endpoint = x + 112;
    right = endpoint;
    bottom = y + 17;
    font_set_face(RACE_FONT_12);
    offset = (font_text_width_spaced(2, text[1], 0) >> 1) - 176;
    draw_spaced_text(layer + 4, x - offset, y, text[1], 0);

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
    return 17;
}

static int setup_row_text_draw(int layer, const char **text, int x, int y, int color);
void font_set_mode(int mode);
void *draw_rect_poly(unsigned int *ot, unsigned int *rect, unsigned int color);

typedef union {
    struct { short left, top, right, bottom; } edges;
    int words[2];
} SetupPageRect;

static inline void setup_set_box_edges(SetupPageRect *r, short x0, short y0, short x1, short y1)
{
    r->edges.left = x0;
    r->edges.top = y0;
    r->edges.right = x1;
    r->edges.bottom = y1;
}

typedef struct {
    signed char kind;
    unsigned char pad[3];
    void *data;
} SetupPageRowEntry;

typedef struct {
    signed char count;
    signed char selected;
    unsigned char after_selected_padding[2];
    SetupPageRowEntry *entries;
    const char *title;
    const char *col1;
    const char *col2;
    unsigned char before_color_padding;
    unsigned char r;
    unsigned char g;
    unsigned char b;
} SetupPageMenu;

void setup_page_draw(int layer, SetupPageMenu *menu, int x, int y, int fb_y, int alpha, int flags)
{
    SetupPageRect box;
    SetupPageRect bounds;
    int count;
    int selected;
    int half_alpha;
    SetupPageRowEntry *entries;
    int color;
    int row_y;
    int i;
    int w;
    short xm3, x242, y5, ym3, x111, y7, x109;
    short y_end, border_bottom;

    entries = menu->entries;
    half_alpha = alpha >> 1;
    count = menu->count;
    selected = menu->selected;

    color = menu_gray_color(alpha >> 2);
    font_set_face(RACE_FONT_8);
    font_set_mode(0);
    w = menu_gray_color(half_alpha);
    font_set_tint(w);
    row_y = 8;

    {
        int o = ((64 - font_text_width_spaced(1, menu->col1, 0)) >> 1) + 112;
        draw_spaced_text(layer, x + o, y, menu->col1, 0);
    }
    {
        int o = ((64 - font_text_width_spaced(1, menu->col2, 0)) >> 1) + 176;
        draw_spaced_text(layer, x + o, y, menu->col2, 0);
    }

    {
        short l = x + 112;
        short r0 = x + 239;
        short b0 = y + 7;
        bounds.edges.left = l;
        bounds.edges.top = y;
        bounds.edges.right = r0;
        bounds.edges.bottom = b0;
        box = bounds;
        draw_rect_poly(layer, &box, color);
    }

    for (i = 0; i < count; i++) {
        int kind = entries->kind;
        int h;

        setup_row_set_color(kind, alpha >> 1);
        switch (kind & 0x1f) {
        case SETUP_ROW_PAIR:
            h = setup_row_pair_draw(layer, entries->data, x, y + (short)row_y, color, alpha);
            break;
        case SETUP_ROW_SINGLE:
            h = setup_row_single_draw(layer, entries->data, x, y + (short)row_y, color, alpha);
            break;
        case SETUP_ROW_GEARS:
            h = setup_row_gears_draw(layer, entries->data, x, y + (short)row_y, color, alpha);
            break;
        case SETUP_ROW_TEXT:
            h = setup_row_text_draw(layer, entries->data, x, y + (short)row_y, color);
            break;
        default:
            h = 0;
            break;
        }

        if (i == selected && (flags & 1)) {
            int lr, lg, lb;
            w = menu_pulse_channel_gtmain(PULSE_CH_R, half_alpha);
            lr = menu->r * w;
            lg = menu->g * w;
            lb = menu->b * w;
            setup_set_box_edges(&bounds, x, row_y + y, x + 111, h + (row_y + y) - 1);
            box = bounds;
            draw_rect_poly(layer, &box, (((lr >> 8) & 0xff) | (((lg >> 8) & 0xff) << 8)) | (((lb >> 8) & 0xff) << 16));
        }
        row_y += h;
        entries++;
    }

    {
        int tr = menu->r * half_alpha;
        int tg = menu->g * half_alpha;
        int tb = menu->b * half_alpha;
        xm3 = x - 3;
        x242 = x + 242;
        y5 = y + 5;
        ym3 = y - 3;
        x111 = x + 111;
        y7 = y + 7;
        x109 = x + 109;
        font_set_tint((((tr >> 8) & 0xff) | (((tg >> 8) & 0xff) << 8)) | (((tb >> 8) & 0xff) << 16));
    }
    font_set_face(RACE_FONT_8);
    draw_spaced_text(layer, x, y - 5, menu->title, 0);

    y_end = row_y + y;
    bounds.edges.left = xm3;
    bounds.edges.top = y_end;
    bounds.edges.bottom = y_end + 2;
    bounds.edges.right = x242;
    box = bounds;
    draw_rect_poly(layer, &box, color);

    {
        short r1 = x - 1;
        __asm__ ("" : "=r"(y) : "0"(y) : "memory");
        border_bottom = row_y + y + 2;
        bounds.edges.left = xm3;
        bounds.edges.right = r1;
        bounds.edges.bottom = border_bottom;
        bounds.edges.top = y5;
    }
    box = bounds;
    draw_rect_poly(layer, &box, color);

    bounds.edges.top = ym3;
    bounds.edges.left = x + 240;
    bounds.edges.bottom = border_bottom;
    bounds.edges.right = x242;
    box = bounds;
    draw_rect_poly(layer, &box, color);

    bounds.edges.top = y5;
    bounds.edges.right = x111;
    bounds.edges.left = xm3;
    bounds.edges.bottom = y7;
    box = bounds;
    draw_rect_poly(layer, &box, color);

    bounds.edges.left = x109;
    bounds.edges.top = ym3;
    bounds.edges.bottom = y - 1;
    bounds.edges.right = x242;
    box = bounds;
    draw_rect_poly(layer, &box, color);

    bounds.edges.left = x109;
    bounds.edges.top = ym3;
    bounds.edges.right = x111;
    bounds.edges.bottom = y7;
    box = bounds;
    draw_rect_poly(layer, &box, color);

    {
        short body_top = y + 8;
        short r0 = x + 239;
        short b0 = y_end - 1;
        short l0 = x;
        int lay = layer + 4;
        bounds.edges.left = l0;
        bounds.edges.top = body_top;
        bounds.edges.right = r0;
        bounds.edges.bottom = b0;
        half_alpha = alpha >> 4;
        box = bounds;
        {
            int c = half_alpha & 0xff;
            draw_rect_poly(lay, &box, (c | (c << 8)) | (c << 16));
        }
        add_tpage_prim(lay, 512);
    }
}
