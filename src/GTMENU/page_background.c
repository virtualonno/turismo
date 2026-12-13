#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "page_node.h"
#include "gtmenu_internal.h"
#include "page_table.h"
#include "page_draw.h"
#include "page_layout_types.h"
#include "gt_crt.h"
#include "gt_render.h"
#include "page_background.h"
#include "tim_block.h"
#include "heap.h"

/* Draws a page's node list into the ordering table, each node by its type. */

typedef struct {
    int *prev;
} PagePrevDrawnNode;

extern PagePrevDrawnNode g_gtmenu_page_prev_drawn_node;

void draw_page_text(void *ot, PageTextDrawNode **node_p);
void apply_volume_noop_us(void *ot, PageImage *node);
void begin_page_anchor(MenuNode *node);
void draw_page_table(void *ot, PageTable **table_p);
void draw_page_box(u_long *ot, PageBox *box);
void apply_page_tag(TagNode *node);

void draw_page_nodes(void *ot, PageNode **head)
{
    PageNode *cur;

    g_gtmenu_page_prev_drawn_node.prev = 0;
    for (cur = *head; cur != 0; cur = cur->next) {
        switch (*cur->data.type) {
        case PAGE_NODE_TEXT:
            draw_page_text(ot, (PageTextDrawNode **)cur);
            g_gtmenu_page_last_drawn_nodes.text_type = cur->data.type;
            break;
        case PAGE_NODE_IMAGE:
            g_gtmenu_page_last_drawn_nodes.image_node = cur;
            apply_volume_noop_us(ot, cur->data.image);
            g_gtmenu_page_last_drawn_nodes.image_type = cur->data.type;
            break;
        case PAGE_NODE_ANCHOR:
            begin_page_anchor((MenuNode *)cur);
            break;
        case PAGE_NODE_TABLE:
            draw_page_table(ot, (PageTable **)cur);
            g_gtmenu_page_last_drawn_nodes.table_type = cur->data.type;
            break;
        case PAGE_NODE_BOX:
            draw_page_box(ot, cur->data.box);
            break;
        default:
            apply_page_tag((TagNode *)cur->data.raw);
            g_gtmenu_page_last_drawn_nodes.tag_type = cur->data.type;
            break;
        }
        g_gtmenu_page_prev_drawn_node.prev = cur->data.type;
    }
    if (g_gtmenu_nav_rects_built == 0) {
        page_build_hit_rects();
        cursor_snap_nearest_rect(320, 240);
    }
}

extern PageLayout g_gtmenu_page_layout;

void reset_page_layout(void)
{
    g_gtmenu_page_layout.font.left = g_gtmenu_page_default_bounds.left;
    g_gtmenu_page_layout.font.right = g_gtmenu_page_default_bounds.right;
    g_gtmenu_page_layout.top = g_gtmenu_page_default_bounds.top;
    g_gtmenu_page_layout.bottom = g_gtmenu_page_default_bounds.bottom;
    g_gtmenu_page_layout.bg_color = 0x00808080;
    g_gtmenu_page_layout.link_color = 0x80;
    g_gtmenu_page_layout.body_text_color = 0;
    g_gtmenu_page_layout.active_link_color = 0x00800000;
    g_gtmenu_page_layout.visited_link_color = 0x00800080;
    g_gtmenu_page_layout.cur_color = 0;
    g_gtmenu_page_layout.flags = 0;
    g_gtmenu_page_layout.table_cursor = 0;
    *(int *)&g_gtmenu_page_layout.image_right = 0;
}

/* The page background texture: uploads a TIM to VRAM and draws it as SPRT tiles. */
int upload_tim_block(TimBlock *block, int xy, int wh);

void draw_background_sprite(void *ot, int tpage, unsigned int xy, unsigned int wh)
{
    int ty;
    int tx;
    SprtPrim *sp;
    TpagePrim *tp;

    ty = (tpage & 0x10) << 4;
    tx = (tpage & 0x0f) << 6;
    sp = (SprtPrim *)g_gpu_pkt_ptr;
    {
        unsigned int link = (unsigned int)sp << 8;
        unsigned int ot_next;
        g_gpu_pkt_ptr = (unsigned char *)(sp + 1);
        LWL_OFF(ot_next, ot, 2);
        SWL_OFF(link, ot, 2);
        SWL_OFF(ot_next, sp, 2);
    }
    sp->len = 4;
    sp->code = 0x647f7f7fU;
    sp->x0 = xy;
    sp->y0 = xy >> 16;
    sp->u = (tx & 0x3f) << (2 - (g_gtmenu_bg_tex_state.rect.mode & 7));
    sp->v = ty;
    sp->clut = g_gtmenu_bg_tex_state.u.s.clut;
    sp->w = wh;
    sp->h = wh >> 16;

    tp = (TpagePrim *)g_gpu_pkt_ptr;
    {
        unsigned int link = (unsigned int)tp << 8;
        unsigned int ot_next;
        g_gpu_pkt_ptr = (unsigned char *)(tp + 1);
        LWL_OFF(ot_next, ot, 2);
        SWL_OFF(link, ot, 2);
        SWL_OFF(ot_next, tp, 2);
    }
    tp->len = 1;
    g_gtmenu_bg_tex_state.u.bf.tx = tx >> 6;
    g_gtmenu_bg_tex_state.u.bf.ty = (ty != 0);
    tp->code = g_gtmenu_bg_tex_state.u.s.tpage | 0xe1000000U;
}

void load_background_tim(int *tim, unsigned int clut_xy, unsigned int img_xy)
{
    TimBlock *img;

    crt_memset(&g_gtmenu_bg_tex_state, 0, sizeof(g_gtmenu_bg_tex_state));
    g_gtmenu_bg_tex_state.rect.mode = tim[1];
    if ((tim[1] & 8) == 0) {
        img = (TimBlock *)(tim + 2);
        upload_tim_block(img, img_xy, -1);
        g_gtmenu_bg_tex_state.rect.y = img_xy >> 16;
        g_gtmenu_bg_tex_state.rect.x = img_xy;
        g_gtmenu_bg_tex_state.rect.w = img->w << (2 - (tim[1] & 7));
        g_gtmenu_bg_tex_state.rect.h = img->h;
    } else {
        int *blk = tim + 2;
        img = (TimBlock *)((char *)blk + tim[2]);
        upload_tim_block((TimBlock *)blk, clut_xy, -1);
        upload_tim_block(img, img_xy, -1);
        g_gtmenu_bg_tex_state.rect.x = img_xy;
        g_gtmenu_bg_tex_state.rect.y = img_xy >> 16;
        g_gtmenu_bg_tex_state.rect.w = img->w << (2 - (tim[1] & 7));
        g_gtmenu_bg_tex_state.rect.h = img->h;
        g_gtmenu_bg_tex_state.u.b.clut_x = clut_xy >> 4;
        g_gtmenu_bg_tex_state.u.b.clut_y = clut_xy >> 16;
        g_gtmenu_bg_tex_state.u.b.tp_x = img_xy >> 6;
        g_gtmenu_bg_tex_state.u.b.tp_y = (unsigned short)(img_xy >> 16) >> 8;
        g_gtmenu_bg_tex_state.u.b.abr = 1;
        g_gtmenu_bg_tex_state.u.b.tp = tim[1] & 3;
    }
}

/* Sets the background drawer's state byte and clears its flag. */

typedef struct MenuBgFadeState {
    signed char state;
    signed char flag;
    short timer;
} MenuBgFadeState;
extern MenuBgFadeState g_gtmenu_bg_fade_state;

void set_background_state(char state)
{
    g_gtmenu_bg_fade_state.flag = 0;
    g_gtmenu_bg_fade_state.state = state;
}

/* Unpacks one archive entry into a stack buffer and loads it into a VRAM rectangle. */

void load_archive_image(int archive, int index, int x, int y, int w, int h)
{
    RECT r;
    u_long buf[0x2000];

    decompress_archive_entry(archive, index, buf, sizeof buf);
    r.x = x;
    r.y = y;
    r.w = w;
    r.h = h;
    LoadImage(&r, buf);
    DrawSync(0);
}

/* Loads a page background: an archive's CLUT and six tiles into VRAM, then sets the background texture. */

typedef struct {
    short value;
    short stride_pair;
} BgTileField;

extern BgTileField k_gtmenu_bg_tile_x_offsets[6];
extern BgTileField k_gtmenu_bg_tile_y_offsets[6];
extern BgTileField k_gtmenu_bg_tile_widths[6];
extern BgTileField k_gtmenu_bg_tile_heights[6];
extern BgTexRect g_gtmenu_bg_tex_rect;

int load_background_image(const char *name, unsigned int clut_xy, unsigned int img_xy)
{
    void *archive;
    int img_x;
    int img_y;
    int clut_x;
    int clut_y;
    int i;
    int clut_x_slot;
    BgTexRect *rect;
    BackgroundTexture *tex;

    archive = menu_img_load(name);
    img_x = img_xy & 0xffff;
    img_y = img_xy >> 16;
    clut_x = clut_xy & 0xffff;
    clut_y = clut_xy >> 16;
    load_archive_image(archive, 0, clut_x, clut_y, 16, 1);
    for (i = 0; i < 6; i++) {
        load_archive_image(
            archive,
            i + 1,
            img_x + k_gtmenu_bg_tile_x_offsets[i].value,
            img_y + k_gtmenu_bg_tile_y_offsets[i].value,
            k_gtmenu_bg_tile_widths[i].value,
            k_gtmenu_bg_tile_heights[i].value);
    }
    heap_free(archive);
    crt_memset(&g_gtmenu_bg_tex_state, 0, sizeof(g_gtmenu_bg_tex_state));
    rect = &g_gtmenu_bg_tex_rect;
    g_gtmenu_bg_tex_rect.w = 192;
    g_gtmenu_bg_tex_rect.h = 480;
    g_gtmenu_bg_tex_rect.x = img_x;
    g_gtmenu_bg_tex_rect.y = img_y;
    rect->mode = (rect->mode & ~7U) | 8U;
    clut_x_slot = clut_x / 16;
    tex = &g_gtmenu_bg_tex_state;
    g_gtmenu_bg_tex_state.fade_flag = 1;
    g_gtmenu_bg_tex_state.fade_timer = 2;
    tex->u.b.clut_x = clut_x_slot;
    tex->u.b.clut_y = clut_y;
    tex->u.b.tp_x = img_x >> 6;
    tex->u.b.tp_y = img_y >> 8;
    tex->u.b.abr = 1;
    tex->u.b.tp = 0;
    return 0;
}

/* Loads a background TIM from menu_img.arc into VRAM and redraws the
   background tiles. */
#ifndef VERSION_EU
int menu_img_load(char *name);
void load_background_tim(int *tim, unsigned int clut_xy, unsigned int img_xy);
void draw_background_tiles(int unused, short y_off);
void heap_free(void *ptr);

int load_and_draw_background_tim(int name, int clut_xy, int img_xy)
{
    int clut_pos;
    int img_pos;
    int tim;

    clut_pos = (clut_xy & 0xffff) | (((unsigned int)clut_xy >> 0x10) << 0x10);
    img_pos = (img_xy & 0xffff) | (((unsigned int)img_xy >> 0x10) << 0x10);
    tim = menu_img_load(name);
    load_background_tim(tim, clut_pos, img_pos);
    heap_free(tim);
    *(char *)&g_gtmenu_bg_redraw_flag = 0;
    draw_background_tiles(0, 0);
    return 0;
}
#endif
