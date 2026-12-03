#include "ordering_table.h"
#include "gtmain_internal.h"

/* Ordering-table pool: links a node in by priority if its slice still fits, then rebuilds the pool. */

extern struct OtPool g_ot_pool_state;

int ot_register(struct OtNode *node)
{
    int inserted;
    struct OtNode *prev;
    unsigned int used;
    int len;
    struct OtNode *next;
    int prio;

    /* pointer walk keeps used and limit addressed off one base register */
    unsigned char *counter = (unsigned char *)&g_ot_pool_state.used;
    unsigned int total = *(unsigned int *)counter + node->len;

    counter += 4;
    if (*(unsigned int *)counter < total) {
        inserted = 0;
    } else {
        unsigned char *field;

        prev = 0;
        field = (unsigned char *)&g_ot_pool_state.used;
        used = *(unsigned int *)field;
        len = node->len;
        *(unsigned int *)field = used + len;
        field -= 12;
        next = *(struct OtNode **)field;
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
