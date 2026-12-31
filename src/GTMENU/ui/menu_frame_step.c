#include "../page_draw.h"
#include "../gtmenu_internal.h"
#include "menu/menu_decls.h"
#include "input/input_decls.h"

void menu_frame_step(int buffer_select)
{
    disp_begin_frame(buffer_select);
    menu_dispatch_frame();
}

struct PageDocNode {
    unsigned char pad_0[4];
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
