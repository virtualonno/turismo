#include "page_draw.h"
#include "gtmenu_internal.h"

void disp_begin_frame(int buf_sel);
void menu_dispatch_frame(void);
void menu_frame_step(int buffer_select)
{
    disp_begin_frame(buffer_select);
    menu_dispatch_frame();
}

struct PageDocNode {
    int pad;
    struct PageDocNode *next;
};
struct PageDocNodeList {
    struct PageDocNode *head;
    struct PageDocNode *tail;
};

void free_page_nodes(void)
{
    struct PageDocNodeList *l = *(struct PageDocNodeList **)&g_gtmenu_page_doc_list;
    struct PageDocNode *p = l->head;
    struct PageDocNode *next;

    while (p != 0) {
        next = p->next;
        free_page_node(p);
        p = next;
    }
    l->tail = 0;
    l->head = 0;
}
