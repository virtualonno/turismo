#include "scroll_menu.h"
#include "screen_rect.h"
#include "texture_sprite.h"
#include "gtos_internal.h"

enum {
    SCROLL_DIR_NONE = 0,
    SCROLL_DIR_UP = 3,
    SCROLL_DIR_DOWN = 4
};

enum {
    SCROLL_ALIGN_CENTER = 0,
    SCROLL_ALIGN_LEFT = 1,
    SCROLL_ALIGN_RIGHT = 2
};

enum {
    SCROLL_ITEM_FONT3 = 0,
    SCROLL_ITEM_FONT2 = 1,
    SCROLL_ITEM_SPRITE = 2,
    SCROLL_ITEM_SPRITE_SCALED = 3,
    SCROLL_ITEM_FONT3_GAP = 4,
    SCROLL_ITEM_FONT2_GAP = 5,
    SCROLL_ITEM_SPRITE_GAP = 6,
    SCROLL_ITEM_SPRITE_SCALED_GAP = 7,
    SCROLL_ITEM_CUSTOM = 8,
    SCROLL_ITEM_CUSTOM_GAP = 9,
    SCROLL_ITEM_CUSTOM_SPRITE = 10,
    SCROLL_ITEM_CUSTOM_SPRITE_GAP = 11,
    SCROLL_ITEM_BAR_FULL = 12,
    SCROLL_ITEM_BAR_FULL_GAP = 13,
    SCROLL_ITEM_BAR_FIT = 14
};

int menu_palette_color(int index, int level);
int menu_gray_color(int gray);
int menu_pulse_channel(int channel, int scale);
void draw_sprite(TextureSprite *sprite, unsigned int *ot, int x, int y, int shade);
void draw_sprite_scaled(TextureSprite *sprite, char *ot, int x, int y, int shade_in, int scale);
void *add_tpage_prim(void *ot, unsigned short mode);
void *draw_rect_poly(void *ot, const void *rect, unsigned int color);
void font_set_face(int font);
void font_set_mode(int code);
void font_set_tint(unsigned int rgb);
int font_string_width(int font, char *s);
void font_print_string(void *ot, int x, int y, const char *str);

/* Renders the visible scroll-menu window with an 8-frame vertical slide/fade transition, selection pulse, and optional row-layout capture. */
void scroll_menu_draw(int ot, struct ScrollMenu *m, int x, int y, int state, int bright, int record_layout, ScrollMenuLayout *layout)
{
    ScreenRect rect;
    short draw_y;
    int start;
    int vis_or_scroll;
    int end;
    int cur;
    int prev_or_first;
    int extra_y;
    struct ScrollMenuItem *it;
    int step;
    int align;
    int no_hl;
    int fade_out_idx = 0;
    int fade_in_idx = 0;
    int count;
    int half;

    font_set_mode(0);
    vis_or_scroll = m->rows;
    draw_y = y;
    half = vis_or_scroll / 2;
    cur = m->selected;
    step = m->item_height + m->item_gap;
    align = m->align_flags & 0x1f;
    no_hl = m->align_flags & 0x20;
    extra_y = m->extra_y;
    start = cur - half;
    if (start < 0) {
        start = 0;
    }
    if (start + vis_or_scroll > m->count) {
        start = m->count - vis_or_scroll;
    }
    end = start + vis_or_scroll;
    prev_or_first = m->previous - half;
    if (prev_or_first < 0) {
        prev_or_first = 0;
    }
    if (prev_or_first + vis_or_scroll > m->count) {
        prev_or_first = m->count - vis_or_scroll;
    }
    if (start != prev_or_first) {
        m->scroll_direction = (start > prev_or_first) ? SCROLL_DIR_UP : SCROLL_DIR_DOWN;
        m->scroll_timer = 8;
    }
    vis_or_scroll = 0;
    if (m->scroll_direction != SCROLL_DIR_NONE) {
        if (--m->scroll_timer <= 0) {
            m->scroll_direction = SCROLL_DIR_NONE;
            m->scroll_timer = 0;
        } else {
            switch (m->scroll_direction) {
            case SCROLL_DIR_UP:
                start--;
                vis_or_scroll = (step * (8 - m->scroll_timer)) / 8;
                draw_y -= vis_or_scroll;
                fade_out_idx = start;
                fade_in_idx = end - 1;
                break;
            case SCROLL_DIR_DOWN:
                end++;
                vis_or_scroll = (step * m->scroll_timer) / 8;
                draw_y -= vis_or_scroll;
                fade_in_idx = start;
                fade_out_idx = end - 1;
                break;
            }
            vis_or_scroll -= step;
        }
    }

    prev_or_first = start;
    count = 0;
    it = &m->items[start];
    for (; start < end; it++, start++, count++) {
        int b;
        short draw_x;
        TextureSprite *spr;

        if (record_layout) {
            layout->idx[count] = start;
        }
        b = bright;
        if (it->flags & 0x40) {
            b >>= 1;
        }
        if (m->scroll_direction != SCROLL_DIR_NONE) {
            if (start == fade_out_idx) {
                b = (b * m->scroll_timer) / 8;
            } else if (start == fade_in_idx) {
                b -= (b * m->scroll_timer) / 8;
            }
        }
        switch (it->flags & 0x3f) {
        case SCROLL_ITEM_SPRITE:
        case SCROLL_ITEM_SPRITE_SCALED:
        case SCROLL_ITEM_CUSTOM_SPRITE:
        case SCROLL_ITEM_CUSTOM_SPRITE_GAP:
            if ((start == cur) & (no_hl == 0)) {
                b = menu_pulse_channel(PULSE_CH_R, b);
            }
            break;
        default:
            if ((start == cur) & (no_hl == 0)) {
                font_set_tint(menu_pulse_color(b >> 1));
            } else {
                font_set_tint(menu_gray_color(b >> 1));
            }
            break;
        }

        draw_x = x;
        switch (it->flags & 0x3f) {
        case SCROLL_ITEM_CUSTOM_GAP:
        case SCROLL_ITEM_CUSTOM_SPRITE_GAP:
            draw_y += extra_y;
            /* fallthrough */
        case SCROLL_ITEM_CUSTOM:
        case SCROLL_ITEM_CUSTOM_SPRITE:
            draw_x = x;
            break;
        case SCROLL_ITEM_SPRITE_SCALED_GAP:
            draw_y += extra_y;
            /* fallthrough */
        case SCROLL_ITEM_SPRITE_SCALED:
            spr = (TextureSprite *)it->data;
            switch (align) {
            case SCROLL_ALIGN_CENTER:
                draw_x = x - ((spr->w * it->param) >> 8);
                break;
            case SCROLL_ALIGN_RIGHT:
                draw_x = x - ((spr->w * it->param) >> 7);
                break;
            }
            draw_sprite_scaled((TextureSprite *)it->data, (char *)(ot + 4), draw_x, draw_y, b >> 1, it->param);
            break;
        case SCROLL_ITEM_SPRITE_GAP:
            draw_y += extra_y;
            /* fallthrough */
        case SCROLL_ITEM_SPRITE: {
            int off;
            spr = (TextureSprite *)it->data;
            switch (align) {
            case SCROLL_ALIGN_CENTER:
                off = spr->w >> 1;
                goto set_x2;
            case SCROLL_ALIGN_RIGHT:
                off = spr->w;
            set_x2:
                draw_x = x - off;
                break;
            }
            draw_sprite(spr, (unsigned int *)(ot + 4), draw_x, draw_y, b >> 1);
            break;
        }
        case SCROLL_ITEM_BAR_FIT: {
            char *str = (char *)it->data;
            int w = font_string_width(2, str);
            ScreenRect *rp;
            goto draw_bar;
        case SCROLL_ITEM_BAR_FULL_GAP:
            draw_y += extra_y;
            /* fallthrough */
        case SCROLL_ITEM_BAR_FULL:
            w = 320;
            str = (char *)it->data;
        draw_bar:
            rp = &rect;
            rect = screen_rect_init(draw_x, draw_y + 17, draw_x + w - 1, draw_y + 17);
            draw_rect_poly((unsigned int *)(ot + 4), (unsigned int *)rp, menu_palette_color(it->param, b) | 0x02000000);
            rect = screen_rect_init(draw_x - 20, draw_y + 3, draw_x - 10, draw_y + 13);
            draw_rect_poly((unsigned int *)(ot + 4), (unsigned int *)rp, menu_palette_color(it->param, b));
            font_set_face(2);
            switch (align) {
            case SCROLL_ALIGN_CENTER:
                draw_x = x - (font_string_width(2, str) >> 1);
                break;
            case SCROLL_ALIGN_RIGHT:
                draw_x = x - font_string_width(2, str);
                break;
            }
            font_print_string(ot + 4, draw_x, draw_y, (int)str);
            break;
        }
        case SCROLL_ITEM_FONT2_GAP:
            draw_y += extra_y;
            /* fallthrough */
        case SCROLL_ITEM_FONT2: {
            char *str = (char *)it->data;
            font_set_face(2);
            switch (align) {
            case SCROLL_ALIGN_CENTER:
                draw_x = x - (font_string_width(2, str) >> 1);
                break;
            case SCROLL_ALIGN_RIGHT:
                draw_x = x - font_string_width(2, str);
                break;
            }
            font_print_string(ot + 4, draw_x, draw_y, (int)str);
            break;
        }
        case SCROLL_ITEM_FONT3_GAP:
            draw_y += extra_y;
            /* fallthrough */
        case SCROLL_ITEM_FONT3:
        default: {
            char *str = (char *)it->data;
            font_set_face(3);
            switch (align) {
            case SCROLL_ALIGN_CENTER:
                draw_x = x - (font_string_width(3, str) >> 1);
                break;
            case SCROLL_ALIGN_RIGHT:
                draw_x = x - font_string_width(3, str);
                break;
            }
            font_print_string(ot + 4, draw_x, draw_y, (int)str);
            break;
        }
        }

        if (record_layout) {
            layout->alpha[count] = b >> 1;
            layout->x[count] = draw_x;
            layout->y[count] = draw_y;
        }
        draw_y += step;
    }

    if (blink_on != 0) {
        int col = menu_palette_color(0, bright);
        if (prev_or_first != 0) {
            draw_arrow_up(ot, x, y - 8, col);
        }
        if (end != m->count) {
            int dy = vis_or_scroll + 9;
            draw_arrow_down(ot, x, draw_y + dy, col);
        }
        add_tpage_prim((unsigned int *)ot, 0x220);
    }
    if (record_layout) {
        layout->scroll_off = vis_or_scroll;
        layout->idx[count] = -1;
    }
}
