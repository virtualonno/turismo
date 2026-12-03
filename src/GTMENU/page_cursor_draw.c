#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "heap.h"
#include "page_draw.h"
#include "page_layout_types.h"
#include "page_node.h"
#include "page_screen.h"
#include "page_table.h"
#include "player_pad.h"
#include "psx_hw.h"
#include "gtmenu_internal.h"

void free_page_table(PageTable *table);

void free_page_node(int node)
{
    int payload;
    int v2;

    payload = *(int *)node;
    if (*(int *)payload == 0x8004) {
        free_page_table(payload);
        v2 = *(int *)node;
    } else {
        v2 = payload;
    }
    heap_free((void *)v2);
    heap_free((void *)node);
}

typedef struct {
    int type;
    int port;
    int before_buttons_reserved;
    int buttons;
    short x;
    short y;
} PadEvent;

extern PadEvent g_gtmenu_pad_input_event;
asm("\t.extern\tg_gtmenu_pad_input_event, 20\n");
static signed char g_gtmenu_pad_init_guard_frames = 3;
void cursor_update_glide(void);
int cursor_navigate_dir_gtmenu(int direction);
void menu_play_sfx_gtmenu(int id);
int scroll_list_is_active_gtmenu(void);
int pad_buttons_to_dir9(int buttons);

int send_pad_event(PadState *pad, int port)
{
    int sent = 0;
    unsigned short mask;
    unsigned short dir;

    if (g_gtmenu_pad_init_guard_frames != 0) {
        g_gtmenu_pad_init_guard_frames--;
        return 0;
    }
    if (g_gtmenu_cursor_gliding != 0) {
        cursor_update_glide();
    }
    g_gtmenu_pad_input_event.x = g_gtmenu_cursor_cur_x;
    g_gtmenu_pad_input_event.y = g_gtmenu_cursor_cur_y;
    g_gtmenu_pad_input_event.port = port;
    mask = pad->held;
    dir = (mask & 0xf0) | (pad->trig & 0xf00);
    if (g_gtmenu_cursor_gliding == 0 && dir != 0) {
        if (scroll_list_is_active_gtmenu() == 0 && port == 0) {
            if (cursor_navigate_dir_gtmenu(pad_buttons_to_dir9(dir)) >= 0) {
                menu_play_sfx_gtmenu(0);
            }
        }
        sent = 1;
        g_gtmenu_pad_input_event.type = 27;
        g_gtmenu_pad_input_event.buttons = mask;
    }
    if ((mask = pad->trig) != 0) {
        sent = 1;
        g_gtmenu_pad_input_event.type = 24;
        g_gtmenu_pad_input_event.buttons = mask;
    } else if ((mask = pad->rel) != 0) {
        sent = 1;
        g_gtmenu_pad_input_event.type = 25;
        g_gtmenu_pad_input_event.buttons = mask;
    } else if ((mask = pad->trig | pad->rep) != 0) {
        sent = 1;
        g_gtmenu_pad_input_event.type = 26;
        g_gtmenu_pad_input_event.buttons = mask;
    }
    if (sent != 0) {
        ((void (*)(PadEvent *))g_gtmenu_active_event_handler)(&g_gtmenu_pad_input_event);
    }
    return sent;
}

int hit_test_cursor(void)
{
    int cursor_x_ptr;
    int v2;
    int v3;
    int v4;
    int v5;
    int v6;

    cursor_x_ptr = (int)(char *)&g_gtmenu_cursor_target_x;
    v2 = (int)(char *)&g_gtmenu_cursor_target_y;
    v3 = *(short *)cursor_x_ptr;
    v4 = *(short *)v2;
    page_widgets_hit_test(v3, v4);
    v5 = *(short *)cursor_x_ptr;
    v6 = *(short *)v2;
    g_gtmenu_hovered_link_cmd = page_link_hit_test(v5, v6);
    return 0;
}

static short saved_x[2] = {0, 0};
static short saved_y[2] = {0, 0};
extern int g_gtmenu_bg_redraw_flag;
struct CursorState {
    char lead_padding[24];
    unsigned char bg_saved;
    unsigned char draw_active;
};
extern struct CursorState g_gtmenu_cursor_render_state;

void draw_cursor(int ot, short x, short y, int save_bg, int by_field)
{
    int field;
    struct CursorState *st = &g_gtmenu_cursor_render_state;
    if (by_field != 0) {
        field = ((*(volatile unsigned int *)GPU_STATUS_ADDR) >> 31) ^ 1;
    } else {
        field = -1;
    }
    if (st->draw_active == 0 && save_bg != 0) {
        cursor_save_bg(ot, x, y, field);
        saved_x[0] = saved_x[1] = x;
        saved_y[0] = saved_y[1] = y;
    } else {
        if (st->bg_saved != 0) {
            if (g_gtmenu_cur_page_id != 0x28f && g_gtmenu_cur_page_id != 0x293 && scroll_list_is_active_gtmenu() == 0) {
                if (g_gtmenu_cur_page_id != 0x2e && g_gtmenu_cur_page_id != 4 && g_gtmenu_cur_page_id != 5 && g_gtmenu_cur_page_id != 6) {
                    draw_pulsing_sprite(ot, x, y);
                }
            }
        }
        if (save_bg != 0) {
            cursor_save_bg(ot, x, y, field);
        }
        page_widgets_draw(ot);
        if (*(char *)&g_gtmenu_bg_redraw_flag != 0) {
#ifdef VERSION_EU
            draw_background_tiles(0, 16);
#else
            draw_background_tiles(0, 0);
#endif
        }
        if (st->bg_saved != 0 && save_bg != 0) {
            if (field < 0) {
                cursor_restore_bg(ot, saved_x[0], saved_y[0], -1);
            } else {
                cursor_restore_bg(ot, saved_x[field], saved_y[field], field);
            }
        } else {
            st->bg_saved = 1;
        }
        if (save_bg != 0) {
            if (field < 0) {
                saved_x[0] = x;
                saved_y[0] = y;
            } else {
                saved_x[field] = x;
                saved_y[field] = y;
            }
        }
    }
}

/* The cursor point, one slot per interlace field. */
struct CursorPos {
    short x[2];
    short y[2];
};
extern struct CursorPos g_gtmenu_cursor_saved_pos;

void store_cursor_pos(int x, int y, int by_field)
{
    if (by_field == 0) {
        g_gtmenu_cursor_saved_pos.x[0] = x;
        g_gtmenu_cursor_saved_pos.y[0] = y;
    } else {
        int field = (*(volatile unsigned int *)GPU_STATUS_ADDR >> 31) ^ 1;
        g_gtmenu_cursor_saved_pos.x[field] = x;
        g_gtmenu_cursor_saved_pos.y[field] = y;
    }
}

extern PageBounds g_gtmenu_page_default_bounds;
extern MenuPageCursorState g_gtmenu_page_cursor_state;

void draw_link_underline(void *ot, PageLinkUnderlineRect r);
void add_page_link_rect(struct PageLinkRectBounds r, struct PageLinkSource *link_src);

void draw_page_text(void *ot, PageTextDrawNode **node_p)
{
    int saved_color = g_gtmenu_page_cursor_state.cur_color;
    unsigned short fh = g_gtmenu_page_cursor_state.font.h;
    unsigned short line_h = g_gtmenu_page_cursor_state.font.dy + fh;
    int total_w = (*node_p)->len * g_gtmenu_page_cursor_state.font.w / 2;
    short fw = g_gtmenu_page_cursor_state.font.w;
    int idx = 0;
    PageLinkUnderlineRect r = { 0, 0, 0, 0 };

    if ((*node_p)->flags & 0x80000000) {
        return;
    }
    (*node_p)->flags |= 0x80000000;

    if (*g_gtmenu_page_cursor_state.f68 == 0x8001) {
        apply_text_align();
    }

    g_gtmenu_page_cursor_state.cur_x = page_align_x(total_w);
    r.x = g_gtmenu_page_cursor_state.cur_x;
    r.y = g_gtmenu_page_cursor_state.cur_y;

    if (g_gtmenu_page_cursor_state.flags & 0x100) {
        g_gtmenu_page_cursor_state.cur_color = g_gtmenu_page_cursor_state.link_color;
    }

    while ((*node_p)->text[idx] != 0) {
        if ((*node_p)->text[idx] & 0x80) {
            unsigned short code = (((*node_p)->text[idx] << 8) | (*node_p)->text[idx + 1]) & 0x7f7f;
            draw_outlined_glyph(jis_to_sjis(code), ot, (fw & 0xffff) | ((fh & 0xffff) << 16), 1);
            idx += 2;
            g_gtmenu_page_cursor_state.cur_x += fw;
        } else {
            idx++;
            g_gtmenu_page_cursor_state.cur_x += fw / 2;
        }

        if ((int)g_gtmenu_page_cursor_state.cur_x + fw >= g_gtmenu_page_cursor_state.font.right) {
            g_gtmenu_page_cursor_state.cur_y += line_h;
            r.h = g_gtmenu_page_cursor_state.cur_y - r.y;
            r.w = g_gtmenu_page_cursor_state.cur_x - r.x;
            end_image_wrap();
            g_gtmenu_page_cursor_state.cur_x = g_gtmenu_page_cursor_state.font.left;

            if (g_gtmenu_page_cursor_state.flags & 0x100) {
                draw_link_underline(ot, r);
                add_page_link_rect(*(struct PageLinkRectBounds *)&r, (struct PageLinkSource *)g_gtmenu_page_cursor_state.f64);
            }
            if (g_gtmenu_page_cursor_state.flags & 0x40000) {
                draw_link_underline(ot, r);
            }

            g_gtmenu_page_cursor_state.cur_x = page_align_x(total_w - idx * fw);
            r.x = g_gtmenu_page_cursor_state.cur_x;
            if (g_gtmenu_page_cursor_state.flags & 0xc0) {
                r.y = g_gtmenu_page_cursor_state.cur_y;
            } else if (g_gtmenu_page_cursor_state.flags & 0x38) {
                g_gtmenu_page_cursor_state.flags &= ~0x38;
                g_gtmenu_page_cursor_state.cur_y = g_gtmenu_page_cursor_state.f72;
                r.y = g_gtmenu_page_cursor_state.cur_y;
                g_gtmenu_page_cursor_state.font.left = g_gtmenu_page_default_bounds.left;
                g_gtmenu_page_cursor_state.cur_x = g_gtmenu_page_default_bounds.left;
                r.x = g_gtmenu_page_default_bounds.left;
            }
            if (g_gtmenu_page_cursor_state.cur_y >= g_gtmenu_page_cursor_state.bottom) {
                break;
            }
        }
    }

    r.w = g_gtmenu_page_cursor_state.cur_x - r.x;
    r.h = g_gtmenu_page_cursor_state.cur_y - r.y;
    if (r.h == 0) {
        r.h = line_h;
    }

    if (g_gtmenu_page_cursor_state.flags & 0x100) {
        draw_link_underline(ot, r);
        g_gtmenu_page_cursor_state.cur_color = saved_color;
        add_page_link_rect(*(struct PageLinkRectBounds *)&r, (struct PageLinkSource *)g_gtmenu_page_cursor_state.f64);
    }
    if (g_gtmenu_page_cursor_state.flags & 0x40000) {
        draw_link_underline(ot, r);
    }
    if (*g_gtmenu_page_cursor_state.f68 == 0x8001 && (g_gtmenu_page_cursor_state.f6C->flags & 0x40)) {
        g_gtmenu_page_cursor_state.font.right = g_gtmenu_page_default_bounds.right;
    }
    g_gtmenu_page_cursor_state.flags &= ~0x20;
}

typedef struct {
    int next;
    PageCursorPoint pos;
} PageLinkAreaAnchor;


int load_mdec_image(void *path, RECT *rect);
void draw_page_rect(unsigned int *ot, unsigned int color, PageRect r);
PageCursorPoint load_page_tim_tex(ImgNode *node, int clut_xy, int img_xy);
PageCursorPoint draw_page_cached_image(void *ot, PageImage *image);

#ifdef VERSION_EU
#define BG_TOP_Y 16
#else
#define BG_TOP_Y 0
#endif

void apply_volume_noop_us(void *ot, PageImage *node)
{
    PageLinkAreaAnchor *anchor = 0;
    int width = g_gtmenu_page_cursor_state.font.right - g_gtmenu_page_cursor_state.font.left;
    PageRect bg = { 0, 256, 0, 0 };
    PageRect r;

    if (node->flags & 0x80000000) {
        return;
    }
    node->flags |= 0x80000000;

    if (node->flags & PAGE_IMAGE_BACKGROUND) {
        if (node->flags & 0x00100000) {
            r.x = 0;
            r.y = BG_TOP_Y;
            r.w = g_gtmenu_page_screen_cfg.w;
            r.h = 480;
            if (load_mdec_image(node->name, (RECT *)&r) == 0) {
                anchor = (PageLinkAreaAnchor *)find_link_area_group(g_gtmenu_page_screen_cfg.bg_anchor_name);
                if (anchor != 0) {
                    anchor->pos.x = 0;
                    anchor->pos.y = BG_TOP_Y;
                }
            }
        } else if (node->flags & 0x00010000) {
            anchor = (PageLinkAreaAnchor *)find_link_area_group(g_gtmenu_page_screen_cfg.bg_anchor_name);
            if (anchor != 0) {
                anchor->pos.x = 0;
                anchor->pos.y = BG_TOP_Y;
            }
        } else if (node->flags & PAGE_IMAGE_SOLID) {
            if (g_gtmenu_cur_page_id == 655) {
                bg.y = 0;
            } else {
                bg.y = g_gtmenu_page_screen_cfg.top;
            }
            bg.w = g_gtmenu_page_screen_cfg.w;
            bg.h = g_gtmenu_page_screen_cfg.h - bg.y;
            draw_page_rect(ot, node->color, bg);
        }
    } else {
        if ((unsigned int)node->tag != 0) {
            anchor = (PageLinkAreaAnchor *)find_link_area_group(node->tag);
        }
        if (node->flags & 0x00010000) {
            {
                int c = g_gtmenu_page_screen_cfg.clut_x;
                int im;
                PageCursorPoint dim;
                c |= g_gtmenu_page_screen_cfg.clut_y << 16;
                im = g_gtmenu_page_screen_cfg.img_x;
                im |= g_gtmenu_page_screen_cfg.img_y << 16;
                dim = load_page_tim_tex((ImgNode *)node, c, im);
                if (dim.x >= width) {
                    g_gtmenu_page_cursor_state.cur_x = g_gtmenu_page_cursor_state.font.left;
                } else {
                    g_gtmenu_page_cursor_state.cur_x = (width - dim.x) / 2;
                }
            }
            {
                PageCursorPoint pos = draw_page_cached_image((void *)get_front_ot(), node);
                if (anchor != 0) {
                    anchor->pos = pos;
                }
            }
        } else if (node->flags & 0x00100000) {
            r.x = g_gtmenu_page_cursor_state.cur_x;
            r.y = g_gtmenu_page_cursor_state.cur_y;
            if (anchor != 0) {
                anchor->pos.x = r.x;
                anchor->pos.y = r.y;
            }
            r.w = g_gtmenu_page_screen_cfg.w;
            r.h = 480;
            load_mdec_image(node->name, (RECT *)&r);
        }
    }
}
