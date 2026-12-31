#include "graphics/ordering_table.h"
#include "../gtmain_internal.h"

/* Ordering-table pool: links a node in by priority if its slice still fits, then rebuilds the pool. */

int ot_register(struct OtNode *node)
{
    int inserted;
    struct OtNode *prev;
    unsigned int used;
    int len;
    struct OtNode *next;
    int prio;

    unsigned int *counter = &g_ot_pool_state.used;
    unsigned int total = *counter + node->len;

    counter++;
    if (*counter < total) {
        inserted = 0;
    } else {
        unsigned int *field;

        prev = 0;
        field = &g_ot_pool_state.used;
        used = *field;
        len = node->len;
        *field = used + len;
        field -= ((char *)&g_ot_pool_state.used - (char *)&g_ot_pool_state) / sizeof(*field);
        next = ((struct OtPool *)field)->head;
        if (next != 0) {
            prio = node->prio;
            do {
                struct OtNode *after;
                if (prio < next->prio) {
                    break;
                }
                after = next->next;
                prev = next;
                next = after;
            } while (next != 0);
        }
        if (prev == 0) {
            g_ot_pool_state.head = node;
        } else {
            prev->next = node;
        }
        if (next != 0) {
            next->prev = node;
        }
        node->prev = prev;
        node->next = next;
        ot_pool_rebuild();
        inserted = 1;
    }
    return inserted;
}

void ot_begin_frame(int buf_sel)
{
    clear_ots(buf_sel);
    prim_buf_select_video(buf_sel);
}
