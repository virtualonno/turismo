/* Draws a page's node list into the ordering table, each node by its type. */
#include "page_node.h"
#include "gtmenu_internal.h"
#include <sys/types.h>
#include "page_table.h"

typedef struct {
    int *prev;
} PagePrevDrawnNode;

typedef struct {
    int *image_type;
    int *unused_slot_1;
    int *text_type;
    int *table_type;
    int *tag_type;
    int *unused_slot_5;
    PageNode *image_node;
} PageLastDrawnNodes;

extern int g_gtmenu_nav_rects_built;
extern PagePrevDrawnNode g_gtmenu_page_prev_drawn_node;
extern PageLastDrawnNodes g_gtmenu_page_last_drawn_nodes;

void draw_page_text(void *ot, void *node_p);
void apply_volume_noop_us(void *ot, PageImage *node);
void begin_page_anchor(void *node);
void draw_page_table(void *ot, PageTable **table_p);
void draw_page_box(u_long *ot, PageBox *box);
void apply_page_tag(void *node);

void draw_page_nodes(void *ot, PageNode **head)
{
    PageNode *cur;

    g_gtmenu_page_prev_drawn_node.prev = 0;
    for (cur = *head; cur != 0; cur = cur->next) {
        switch (*cur->data.type) {
        case PAGE_NODE_TEXT:
            draw_page_text(ot, cur);
            g_gtmenu_page_last_drawn_nodes.text_type = cur->data.type;
            break;
        case PAGE_NODE_IMAGE:
            g_gtmenu_page_last_drawn_nodes.image_node = cur;
            apply_volume_noop_us(ot, cur->data.image);
            g_gtmenu_page_last_drawn_nodes.image_type = cur->data.type;
            break;
        case PAGE_NODE_ANCHOR:
            begin_page_anchor(cur);
            break;
        case PAGE_NODE_TABLE:
            draw_page_table(ot, cur);
            g_gtmenu_page_last_drawn_nodes.table_type = cur->data.type;
            break;
        case PAGE_NODE_BOX:
            draw_page_box(ot, cur->data.box);
            break;
        default:
            apply_page_tag(cur->data.raw);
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
