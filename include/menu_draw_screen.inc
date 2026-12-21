#include "font_glyph.h"
#include "menu_context.h"
#include "texture_sprite.h"

enum {
    MENU_HDR_ALIGN_LEFT = 0,
    MENU_HDR_ALIGN_RIGHT = 1,
    MENU_HDR_ALIGN_CENTER = 2,
    MENU_HDR_ALIGN_SPLASH = 3
};

enum {
    MENU_FOOTER_DEFAULT = 0,
    MENU_FOOTER_SELECT = 1,
    MENU_FOOTER_CANCEL_LEFT = 2,
    MENU_FOOTER_CANCEL_CENTER = 3,
    MENU_FOOTER_NONE = 4
};

typedef union {
    struct {
        short left;
        short top;
        short right;
        short bottom;
    } edge;
    unsigned int words[2];
} MenuDrawRect;

#if GT_LOCALE_JP
extern struct FontGlyph k_gtmain_ui_font_glyphs[];
extern unsigned short g_gtmain_ui_font_clut_id;
#endif
extern IconInfo k_gtos_frontend_icon_table[];
extern int g_gtmain_active_draw_buf_idx;

int menu_palette_color(int index, int level);
#if GT_LOCALE_WEST
void draw_spaced_text(void *ot, int x, int y, const char *text, int spacing);
int font_text_width_spaced(int font, char *str, int spacing);
#else
int font_text_width(unsigned char *);
#endif
void *add_draw_area(unsigned int *ot, unsigned int offset, unsigned int top_left, unsigned int bottom_right);
void font_set_face(int font);
void font_set_mode(int code);
void font_set_tint(unsigned int rgb);
int font_string_width(int font, char *s);
void font_print_string(void *ot, int x, int y, const char *str);

/* The second byte of the screen flags selects the title layout. */
static __inline__ int menu_header_alignment(const struct GTScreenDescriptor *entry)
{
    return ((const signed char *)&entry->flags)[1];
}

static __inline__ void draw_box_ot(MenuDrawRect *dst, unsigned int *ot, short left, short top, short right, short bottom, unsigned int col)
{
    MenuDrawRect t = { { left, top, right, bottom } };
    *dst = t;
    draw_rect_poly(ot, dst->words, col);
}

static __inline__ void set_rect(MenuDrawRect *dst, short left, short top, short right, short bottom)
{
    MenuDrawRect t = { { left, top, right, bottom } };
    *dst = t;
}

#define DRAW_LINE(ot_, x0_, y0_, x1_, y1_, col_) { \
    set_rect(&box, (x0_), (y0_), (x1_), (y1_)); \
    draw_rect_poly((ot_), box.words, (col_)); \
}

#define DRAW_BAR(ot_, x0_, y0_, x1_, y1_, col_) do { \
    set_rect(&box, (x0_), (y0_), (x1_), (y1_)); \
    draw_rect_poly((ot_), box.words, (col_)); \
} while (0)

/* Fades header text linearly across a 180-pixel vertical slide and draws into the active 240-line framebuffer half. */
#if GT_LOCALE_WEST
void menu_draw_screen(struct MenuContext *ctx, int x_off, int y_off, int mode)
{
    MenuDrawRect box;
    unsigned int *ot;
    int fb_y;
    struct GTScreenDescriptor *entry;
    int centered;
    unsigned char flag;
    int t;
    char *str;
    int w;
    int y;
    int x;
    unsigned int col;
    int bright;

    ot = (unsigned int *)ctx->ot_node.cur + 1;
    fb_y = (g_gtmain_active_draw_buf_idx == 0) ? 240 : 0;
    flag = ctx->use_bmp_header;
    t = y_off;
    if (y_off < 0) {
        t = -y_off;
    }
    if (t > 180) {
        t = 180;
    }
    t = ((180 - t) * 255) / 180;

    /* During a slide the outgoing screen keeps its own title and draw callback. */
    entry = ctx->screens[ctx->depth];
    if (mode == 1) {
        entry = ctx->leaving;
    }
    str = entry->title;
    if (str != 0) {
        centered = 0;
        if (flag == 0) {
            w = font_text_width_spaced(3, (char *)str, 0);
            {
                int d;
                switch (menu_header_alignment(entry)) {
                    case MENU_HDR_ALIGN_LEFT:
                        x = x_off + 16;
                        y = y_off + 19;
                        break;
                    case MENU_HDR_ALIGN_CENTER:
                        d = (w >> 1) - 160;
                        x = x_off - d;
                        goto set_y19;
                    case MENU_HDR_ALIGN_RIGHT:
                    default:
                        d = w - 304;
                        x = x_off - d;
                    set_y19:
                        y = y_off + 19;
                        break;
                }
            }
            {
                unsigned int *ot4;
                set_rect(&box, x, y + 19, x + w - 1, y + 19);
                ot4 = ot + 4;
                draw_rect_poly(ot4, box.words, (unsigned char)t);
                bright = t >> 1;
                font_set_face(3);
                font_set_mode(2);
                font_set_tint((bright & 0xff) | ((bright & 0xff) << 8) | ((bright & 0xff) << 16));
                draw_spaced_text(ot4, x, y - 5, str, 0);
            }
        } else {
            bright = t >> 1;
            font_set_face(3);
            font_set_mode(2);
            font_set_tint((bright & 0xff) | ((bright & 0xff) << 8) | ((bright & 0xff) << 16));
            w = font_string_width(3, str);
            x = x_off + ((320 - w) >> 1);
            if (menu_header_alignment(entry) != MENU_HDR_ALIGN_LEFT) {
                if (menu_header_alignment(entry) == MENU_HDR_ALIGN_SPLASH) {
                    y = y_off + 109;
                    centered = 1;
                    goto draw_sys_text;
                }
            } else {
                x = x_off + 16;
            }
            y = y_off + 17;
        draw_sys_text:
            {
                unsigned int *ot4 = ot + 4;
                font_print_string(ot4, x, y, str);
                DRAW_BAR(ot4, x, y + 24, x + w - 1, y + 24, (unsigned char)t);
            }
        }

        col = menu_palette_color((unsigned char)entry->banner_palette, t);
        if (!centered) {
            DRAW_BAR(ot + 4, x_off, y_off, x_off + 319, y_off + 27, col);
        } else {
            unsigned int *ot4;
            int left_w;
            int rx;
            set_rect(&box, x_off, y + 13, x - 3, y + 14);
            ot4 = ot + 4;
            draw_rect_poly(ot4, box.words, col);
            left_w = x - x_off;
            rx = left_w - 322;
            rx = x_off - rx;
            DRAW_BAR(ot4, rx, y + 13, rx + left_w - 3, y + 14, col);
        }

        call_draw_callback(entry->draw, (int)(ot + 8), x_off, y_off, fb_y, t);

        if (flag == 0) {
            /* The callback draws above the footer. The header and icons use all 240 lines. */
            add_draw_area(ot + 16, fb_y << 11, fb_y << 10, ((fb_y + 207) << 10) | 0x13f);
            col = 0x00808080;
            if (mode == 0) {
                switch (ctx->footer_mode & 0xf) {
                    case MENU_FOOTER_DEFAULT:
                    case MENU_FOOTER_SELECT:
                    case MENU_FOOTER_NONE:
                        break;
                    case MENU_FOOTER_CANCEL_LEFT:
                        add_sprite_prim(ot, 0x00d00070, k_gtos_frontend_icon_table[4].uv, k_gtos_frontend_icon_table[4].wh, col);
                        break;
                    case MENU_FOOTER_CANCEL_CENTER:
                        add_sprite_prim(ot, 0x00d00078, k_gtos_frontend_icon_table[4].uv, k_gtos_frontend_icon_table[4].wh, col);
                        break;
                }
                x = 192;
                y = ((ctx->pad_raw[0][1] & 0xf0) == PAD_TYPE_NEGCON) ? 1 : 0;
                if (ctx->footer_mode & 0x10) {
                    x = 160;
                    y += 2;
                }
                {
                    IconInfo *ic = &k_gtos_frontend_icon_table[y];
                    add_sprite_prim(ot, (x & 0xffff) | 0x00d00000, ic->uv, ic->wh, col);
                }
            }
            draw_box_ot(&box, ot, 0, 208, 319, 208, 0x00333333);
            add_tpage_prim(ot, (unsigned short)(((signed char)(k_gtos_frontend_icon_table[0].tpage | 0x20)) | 0x200));
        }
        add_draw_area(ot + 4, fb_y << 11, fb_y << 10, ((fb_y + 239) << 10) | 0x13f);
    }
    add_draw_area(ot + 4090, fb_y << 11, fb_y << 10, ((fb_y + 239) << 10) | 0x13f);
}
#else
void menu_draw_screen(struct MenuContext *ctx, int x_off, int y_off, int mode)
{
    MenuDrawRect box;
    int fb_y;
    struct GTScreenDescriptor *entry;
    int centered;
    unsigned char flag;
    int t;
    unsigned int *ot;
    char *str;
    int w;
    int y;
    int x;
    unsigned int col;
    int bright;

    t = y_off;
    ot = (unsigned int *)ctx->ot_node.cur + 1;
    fb_y = (g_gtmain_active_draw_buf_idx == 0) ? 240 : 0;
    flag = ctx->use_bmp_header;
    if (y_off < 0) {
        t = -y_off;
    }
    if (t > 180) {
        t = 180;
    }
    t = ((180 - t) * 255) / 180;

    /* During a slide the outgoing screen keeps its own title and draw callback. */
    entry = ctx->screens[ctx->depth];
    if (mode == 1) {
        entry = ctx->leaving;
    }
    str = entry->title;
    if (str != 0) {
        centered = 0;
        if (flag == 0) {
            unsigned char ch;
            w = font_text_width((unsigned char *)str);
            {
                int d;
                switch (menu_header_alignment(entry)) {
                    case MENU_HDR_ALIGN_LEFT:
                        x = x_off + 16;
                        y = y_off + 19;
                        break;
                    case MENU_HDR_ALIGN_CENTER:
                        d = (w >> 1) - 160;
                        x = x_off - d;
                        y = y_off + 19;
                        break;
                    case MENU_HDR_ALIGN_RIGHT:
                    default:
                        d = w - 304;
                        x = x_off - d;
                        y = y_off + 19;
                        break;
                }
            }
            DRAW_LINE(ot + 4, x, y + 20, x + w - 1, y + 20, (unsigned char)t);
            bright = t >> 1;
            ch = (unsigned char)*str++;
            if (ch != 0) {
                unsigned int y_hi = y << 16;
                unsigned int glyphs = (unsigned int)k_gtmain_ui_font_glyphs;
                unsigned int rgb = ((bright & 0xff) | ((bright & 0xff) << 8) | ((bright & 0xff) << 16)) | 0x03000000;
                do {
                    unsigned int xy = (x & 0xffff) | y_hi;
                    struct FontGlyph *g = (struct FontGlyph *)(((unsigned int)ch << 3) + glyphs);
                    add_sprite_prim(ot + 4, xy, g->uv | (g_gtmain_ui_font_clut_id << 16), g->wh, rgb);
                    ch = (unsigned char)*str++;
                    x += g->adv;
                } while (ch != 0);
            }
            add_tpage_prim(ot + 4, 552);
        } else {
            bright = t >> 1;
            font_set_face(3);
            font_set_mode(2);
            font_set_tint((bright & 0xff) | ((bright & 0xff) << 8) | ((bright & 0xff) << 16));
            w = font_string_width(3, str);
            x = x_off + ((320 - w) >> 1);
            if (menu_header_alignment(entry) != MENU_HDR_ALIGN_LEFT) {
                if (menu_header_alignment(entry) == MENU_HDR_ALIGN_SPLASH) {
                    y = y_off + 109;
                    centered = 1;
                    goto draw_sys_text;
                }
            } else {
                x = x_off + 16;
            }
            y = y_off + 17;
        draw_sys_text:
            font_print_string(ot + 4, x, y, str);
            DRAW_LINE(ot + 4, x, y + 24, x + w - 1, y + 24, (unsigned char)t);
        }

        col = menu_palette_color((unsigned char)entry->banner_palette, t);
        if (!centered) {
            DRAW_BAR(ot + 4, x_off, y_off, x_off + 319, y_off + 27, col);
        } else {
            int left_w;
            int rx;
            DRAW_BAR(ot + 4, x_off, y + 13, x - 3, y + 14, col);
            left_w = x - x_off;
            rx = left_w - 322;
            rx = x_off - rx;
            DRAW_BAR(ot + 4, rx, y + 13, rx + left_w - 3, y + 14, col);
        }

        call_draw_callback(entry->draw, (int)(ot + 8), x_off, y_off, fb_y, t);

        if (flag == 0) {
            /* The callback draws above the footer. The header and icons use all 240 lines. */
            add_draw_area(ot + 16, fb_y << 11, fb_y << 10, ((fb_y + 207) << 10) | 0x13f);
            col = 0x00808080;
            if (mode == 0) {
                switch (ctx->footer_mode & 0xf) {
                    case MENU_FOOTER_DEFAULT:
                        x = 112;
                        y = 4;
                        break;
                    case MENU_FOOTER_SELECT:
                        x = 128;
                        y = 5;
                        break;
                    case MENU_FOOTER_CANCEL_LEFT:
                        x = 128;
                        y = 5;
                        add_sprite_prim(ot, 0x00d00030, k_gtos_frontend_icon_table[6].uv, k_gtos_frontend_icon_table[6].wh, col);
                        break;
                    case MENU_FOOTER_CANCEL_CENTER:
                        x = 56;
                        y = 5;
                        add_sprite_prim(ot, 0x00d00078, k_gtos_frontend_icon_table[6].uv, k_gtos_frontend_icon_table[6].wh, col);
                        break;
                    case MENU_FOOTER_NONE:
                        y = -1;
                        break;
                }
                if (y >= 0) {
                    IconInfo *ic = &k_gtos_frontend_icon_table[y];
                    add_sprite_prim(ot, (x & 0xffff) | 0x00d00000, ic->uv, ic->wh, col);
                }
                x = 192;
                y = ((ctx->pad_raw[0][1] & 0xf0) == PAD_TYPE_NEGCON) ? 1 : 0;
                if (ctx->footer_mode & 0x10) {
                    x = 160;
                    y += 2;
                }
                {
                    IconInfo *ic = &k_gtos_frontend_icon_table[y];
                    add_sprite_prim(ot, (x & 0xffff) | 0x00d00000, ic->uv, ic->wh, col);
                }
            }
            draw_box_ot(&box, ot, 0, 208, 319, 208, 0x00333333);
            add_tpage_prim(ot, (unsigned short)(((signed char)(k_gtos_frontend_icon_table[0].tpage | 0x20)) | 0x200));
        }
        add_draw_area(ot + 4, fb_y << 11, fb_y << 10, ((fb_y + 239) << 10) | 0x13f);
    }
    add_draw_area(ot + 4090, fb_y << 11, fb_y << 10, ((fb_y + 239) << 10) | 0x13f);
}
#endif
