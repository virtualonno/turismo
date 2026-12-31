#include "../ot_pool.h"

/* Links a node into the ordering-table pool in priority order, if its length still fits. */

int gtmenu_ot_insert(struct OtNode *node)
{
    int inserted;
    struct OtNode *prev;
    struct OtNode *cur;
    int prio;

    /* local pointer preserves base-register addressing for used and limit */
    unsigned int *counter = &g_gtmenu_ot_pool.used;
    unsigned int total = *counter + node->len;

    counter = &g_gtmenu_ot_pool.limit;
    if (*counter < total) {
        inserted = 0;
    } else {
        void *field;

        prev = 0;
        field = &g_gtmenu_ot_pool.used;
        *(unsigned int *)field += node->len;
        field = &g_gtmenu_ot_pool.head;
        cur = *(struct OtNode **)field;
        if (cur != 0) {
            prio = node->prio;
            do {
                struct OtNode *next;
                if (prio < cur->prio)
                    break;
                next = cur->next;
                prev = cur;
                cur = next;
            } while (cur != 0);
        }
        if (prev == 0) {
            g_gtmenu_ot_pool.head = node;
        } else {
            prev->next = node;
        }
        if (cur != 0) {
            cur->prev = node;
        }
        node->prev = prev;
        node->next = cur;
        gtmenu_ot_assign_slices();
        inserted = 1;
    }
    return inserted;
}

/* Unlinks a node from the ordering-table pool and returns its length to the pool. */

void gtmenu_ot_remove(struct OtNode *node)
{
    struct OtNode *prev;
    struct OtNode *next;

    g_gtmenu_ot_pool.used -= node->len;
    prev = node->prev;
    next = node->next;
    if (prev == 0) {
        g_gtmenu_ot_pool.head = next;
    } else {
        prev->next = next;
    }
    if (next != 0) {
        next->prev = prev;
    }
    gtmenu_ot_assign_slices();
}
