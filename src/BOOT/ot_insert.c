#include "ordering_table.h"
#include "boot_internal.h"

extern struct OtPool g_boot_ot_pool_state;

int boot_ot_insert(struct OtNode *node)
{
    struct OtNode *prev;
    struct OtNode *cur;

    if (g_boot_ot_pool_state.used + node->len > g_boot_ot_pool_state.limit) {
        return 0;
    }
    g_boot_ot_pool_state.used += node->len;
    prev = 0;
    cur = g_boot_ot_pool_state.head;
    if (cur != 0) {
        int prio = node->prio;
        do {
            struct OtNode *next;
            if (prio < cur->prio) {
                break;
            }
            next = cur->next;
            prev = cur;
            cur = next;
        } while (cur != 0);
    }
    if (prev == 0) {
        g_boot_ot_pool_state.head = node;
    } else {
        prev->next = node;
    }
    if (cur != 0) {
        cur->prev = node;
    }
    node->prev = prev;
    node->next = cur;
    ot_pool_layout();
    return 1;
}
